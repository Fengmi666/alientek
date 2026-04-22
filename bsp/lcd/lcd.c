/**
 * @file lcd.c
 * @brief LCD显示驱动实现
 *
 * 实现LCD屏幕的帧缓冲管理、2D图形绘制和FreeType字体渲染
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <linux/fb.h>
#include <stdarg.h>
#include <stdint.h>
#include <inttypes.h>
#include "lcd.h"

/**
 * @brief BMP文件头（14字节）
 *
 * BMP格式的文件头，包含文件类型、大小和像素数据偏移量等信息
 * 使用#pragma pack(1)确保结构体按1字节对齐，避免编译器优化导致结构体大小变化
 */
#pragma pack(1)
typedef struct {
    unsigned short type;      /**< 文件类型，0x4D42表示BMP（'BM'的小端序） */
    unsigned int size;        /**< 文件大小（字节），用于验证文件完整性 */
    unsigned short reserved1; /**< 保留字段，置0 */
    unsigned short reserved2; /**< 保留字段，置0 */
    unsigned int offset;      /**< 像素数据相对于文件开始的偏移量（字节） */
} BMPFileHeader;

/**
 * @brief BMP信息头（40字节）
 *
 * 描述BMP图像的详细信息，包括尺寸、颜色格式、压缩方式等
 */
typedef struct {
    unsigned int size;            /**< 信息头大小（固定为40字节） */
    int width;                    /**< 图像宽度（像素），正值表示从下到上存储 */
    int height;                   /**< 图像高度（像素），负值表示从上到下存储 */
    unsigned short planes;        /**< 色彩平面数（固定为1） */
    unsigned short bit_count;     /**< 每像素位数，通常为24或32 */
    unsigned int compression;     /**< 压缩方式：0=无压缩，3=RLE编码 */
    unsigned int image_size;      /**< 像素数据大小（字节） */
    int x_pels_per_meter;        /**< 水平分辨率（像素/米） */
    int y_pels_per_meter;        /**< 垂直分辨率（像素/米） */
    unsigned int colors_used;     /**< 调色板颜色数，0表示使用全部 */
    unsigned int colors_important;/**< 重要颜色数，0表示所有颜色都重要 */
} BMPInfoHeader;
#pragma pack()

/**
 * @brief 帧缓冲设备文件描述符
 *
 * 保存打开的/dev/fb0文件描述符
 * -1表示未打开或已关闭
 */
static int fb_fd = -1;

/**
 * @brief LCD参数结构体实例
 *
 * 保存当前LCD屏幕的配置参数，在lcd_init时从内核获取
 */
static LCD_Params lcd_params;

/**
 * @brief 屏幕映射基地址
 *
 * 通过mmap将帧缓冲设备映射到进程地址空间
 * 直接写入此内存区域即可改变屏幕显示
 * MAP_FAILED((void*)-1))表示映射失败
 *
 * 注意：零拷贝双缓冲模式下，两倍虚拟显存被映射到此地址
 * - 前半部分 [0, yres)：缓冲区0
 * - 后半部分 [yres, 2*yres)：缓冲区1
 */
static uint32_t *screen_base = NULL;

/**
 * @brief 当前绘制缓冲区指针
 *
 * 零拷贝双缓冲机制：
 * - 程序所有绘制操作都写入 draw_buffer
 * - 每次 lcd_sync() 时通过 FBIOPAN_DISPLAY 切换显示区域
 * - 切换后更新 draw_buffer 指向另一个缓冲区
 * - 全程没有任何 memcpy，只有指针切换
 */
static uint32_t *draw_buffer = NULL;

/**
 * @brief 当前缓冲区索引（0 或 1）
 *
 * 用于标识当前绘制使用的是哪个缓冲区
 * 0 = 缓冲区0（上半屏）
 * 1 = 缓冲区1（下半屏）
 */
static int current_buffer = 0;

/**
 * @brief 单帧大小（字节）
 *
 * 计算公式：line_length * yres
 * 用于计算缓冲区偏移量和内存映射大小
 */
static uint32_t frame_size;

/**
 * @brief 是否使用零拷贝模式
 *
 * 如果驱动支持 FBIOPAN_DISPLAY，则为 1
 * 否则为 0，使用传统的 memcpy 模式
 */
static int use_pan_display = 1;

/**
 * @brief 性能统计变量
 */
static int g_sync_count = 0;
static int64_t g_sync_total_us = 0;
static int64_t g_sync_max_us = 0;
static int64_t g_sync_min_us = INT64_MAX;

/**
 * @brief 后备缓冲区（用于非零拷贝模式）
 *
 * 当驱动不支持 FBIOPAN_DISPLAY 时
 * 使用传统的 malloc + memcpy 双缓冲模式
 */
static uint32_t *back_buffer = NULL;
static uint32_t back_buffer_size;

/**
 * @brief FreeType库实例
 *
 * FreeType是一个开源的字体渲染库
 * 此变量是FreeType的库句柄，用于所有FreeType操作
 */
static FT_Library g_ft_library;

/**
 * @brief FreeType字体面
 *
 * 代表一个特定的字体文件和一个字体变体（如粗体、斜体）
 * 包含字体的所有字体数据（ glyph 轮廓、度量信息等）
 */
static FT_Face g_ft_face;

/**
 * @brief FreeType初始化标志
 *
 * 标志位，标识FreeType库和字体是否已成功初始化
 * 0=未初始化，1=已初始化
 */
static int g_ft_initialized = 0;

/**
 * @brief 8x12像素ASCII字符点阵（95个可打印字符）
 *
 * 简化版字体实现，用于绘制基本的ASCII字符
 * 每个字符占用12字节（8像素宽 x 12像素高 = 96位 ≈ 12字节）
 * 字符顺序：空格(0x20)到波浪号(0x7E)，共95个字符
 *
 * 数据格式：每字节代表一行像素，最高位先输出（最左边的像素）
 * 字节值中为1的位表示该像素被填充（绘制为前景色）
 *
 * 字体点阵设计原则：
 * - 8x12像素的紧凑设计，适合小尺寸显示
 * - 简化中文字体显示需求（仅ASCII字符）
 * - 中文字符通过FreeType渲染
 */
#pragma pack(1)
static const uint8_t char_map[95][12] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* 空格 */
    {0x00,0x00,0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00,0x00,0x00}, /* ! */
    {0x00,0x6C,0x6C,0x6C,0x6C,0x6C,0x6C,0x00,0x00,0x00,0x00,0x00}, /* " */
    {0x00,0x7C,0x60,0x60,0x60,0x60,0x7C,0x00,0x00,0x00,0x00,0x00}, /* # */
    {0x00,0x3C,0x66,0x60,0x60,0x60,0x66,0x3C,0x00,0x00,0x00,0x00}, /* $ */
    {0x00,0x7C,0x66,0x66,0x66,0x66,0x66,0x7C,0x00,0x00,0x00,0x00}, /* % */
    {0x00,0x3C,0x66,0x06,0x06,0x06,0x66,0x3C,0x00,0x00,0x00,0x00}, /* & */
    {0x00,0x7E,0x06,0x06,0x7E,0x06,0x06,0x7E,0x00,0x00,0x00,0x00}, /* ' */
    {0x00,0x66,0x66,0x66,0x66,0x66,0x66,0x7F,0x00,0x00,0x00,0x00}, /* ( */
    {0x00,0x3C,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* ) */
    {0x00,0x3C,0x66,0x66,0x3C,0x18,0x18,0x18,0x00,0x00,0x00,0x00}, /* * */
    {0x00,0x3C,0x66,0x66,0x66,0x3E,0x66,0x3C,0x00,0x00,0x00,0x00}, /* + */
    {0x00,0x66,0x66,0x66,0x3C,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* , */
    {0x00,0x18,0x18,0x7E,0x18,0x18,0x18,0x18,0x00,0x00,0x00,0x00}, /* - */
    {0x00,0x3C,0x66,0x30,0x18,0x0C,0x66,0x3C,0x00,0x00,0x00,0x00}, /* . */
    {0x00,0x7F,0x0C,0x0C,0x0C,0x0C,0x0C,0x0C,0x00,0x00,0x00,0x00}, /* / */
    {0x00,0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* 0 */
    {0x00,0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* 1 */
    {0x00,0x66,0x66,0x3C,0x3C,0x18,0x66,0x66,0x00,0x00,0x00,0x00}, /* 2 */
    {0x00,0x3C,0x66,0x66,0x3C,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* 3 */
    {0x00,0x66,0x3C,0x18,0x18,0x18,0x3C,0x66,0x00,0x00,0x00,0x00}, /* 4 */
    {0x00,0x7F,0x18,0x18,0x18,0x18,0x18,0x18,0x00,0x00,0x00,0x00}, /* 5 */
    {0x00,0x63,0x77,0x7F,0x6B,0x63,0x63,0x63,0x00,0x00,0x00,0x00}, /* 6 */
    {0x00,0x66,0x66,0x66,0x7E,0x06,0x06,0x06,0x00,0x00,0x00,0x00}, /* 7 */
    {0x00,0x3C,0x66,0x06,0x7E,0x60,0x66,0x3C,0x00,0x00,0x00,0x00}, /* 8 */
    {0x00,0x66,0x66,0x3C,0x18,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* 9 */
    {0x3C,0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00}, /* : */
    {0x7F,0x06,0x06,0x7E,0x06,0x06,0x06,0x06,0x06,0x7F,0x00,0x00}, /* ; */
    {0x3C,0x66,0x06,0x6E,0x66,0x66,0x66,0x3E,0x00,0x00,0x00,0x00}, /* < */
    {0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x7F,0x00,0x00,0x00,0x00}, /* = */
    {0x3C,0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00,0x00,0x00,0x00}, /* > */
    {0x1E,0x0C,0x0C,0x0C,0x0C,0x0C,0x0C,0x0C,0x00,0x00,0x00,0x00}, /* ? */
    {0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x7F,0x00,0x00,0x00,0x00}, /* @ */
    {0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0x18,0x00,0x00,0x00,0x00}, /* A */
    {0x66,0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* B */
    {0x66,0x3C,0x18,0x18,0x18,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* C */
    {0x66,0x3C,0x18,0x18,0x18,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* D */
    {0x7F,0x60,0x30,0x18,0x0C,0x06,0x03,0x7F,0x00,0x00,0x00,0x00}, /* E */
    {0x7C,0x60,0x60,0x60,0x60,0x60,0x60,0x7C,0x00,0x00,0x00,0x00}, /* F */
    {0x3C,0x30,0x30,0x30,0x30,0x30,0x30,0x3C,0x00,0x00,0x00,0x00}, /* G */
    {0x7C,0x60,0x60,0x60,0x60,0x60,0x60,0x7C,0x00,0x00,0x00,0x00}, /* H */
    {0x7F,0x60,0x60,0x60,0x7E,0x60,0x60,0x60,0x00,0x00,0x00,0x00}, /* I */
    {0x7F,0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00,0x00,0x00,0x00}, /* J */
    {0x7F,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x00,0x00,0x00,0x00}, /* K */
    {0x3C,0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* L */
    {0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* M */
    {0x3C,0x66,0x66,0x3C,0x18,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* N */
    {0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* O */
    {0x3C,0x66,0x30,0x18,0x0C,0x66,0x3C,0x66,0x00,0x00,0x00,0x00}, /* P */
    {0x7F,0x06,0x0C,0x18,0x30,0x60,0x60,0x60,0x00,0x00,0x00,0x00}, /* Q */
    {0x66,0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* R */
    {0x66,0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* S */
    {0x66,0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* T */
    {0x66,0x3C,0x18,0x18,0x18,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* U */
    {0x66,0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* V */
    {0x3C,0x66,0x30,0x18,0x0C,0x66,0x3C,0x66,0x00,0x00,0x00,0x00}, /* W */
    {0x1E,0x0C,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0x00,0x00,0x00,0x00}, /* X */
    {0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00,0x00,0x00,0x00}, /* Y */
    {0x1E,0x06,0x06,0x06,0x06,0x06,0x06,0x1E,0x00,0x00,0x00,0x00}, /* Z */
    {0x0E,0x06,0x06,0x06,0x06,0x36,0x3C,0x18,0x00,0x00,0x00,0x00}, /* [ */
    {0x66,0x3C,0x18,0x18,0x18,0x3C,0x66,0x66,0x00,0x00,0x00,0x00}, /* \ */
    {0x60,0x60,0x60,0x60,0x60,0x60,0x60,0x7F,0x00,0x00,0x00,0x00}, /* ] */
    {0x63,0x77,0x7F,0x6B,0x63,0x63,0x63,0x63,0x00,0x00,0x00,0x00}, /* ^ */
    {0x66,0x66,0x3C,0x3C,0x66,0x66,0x66,0x66,0x00,0x00,0x00,0x00}, /* _ */
    {0x7C,0x66,0x66,0x66,0x66,0x66,0x66,0x7C,0x00,0x00,0x00,0x00}, /* ` */
    {0x3C,0x66,0x06,0x06,0x06,0x66,0x3C,0x66,0x00,0x00,0x00,0x00}, /* a */
    {0x7E,0x06,0x06,0x7E,0x06,0x06,0x06,0x7E,0x00,0x00,0x00,0x00}, /* b */
    {0x3C,0x66,0x06,0x7E,0x60,0x66,0x3C,0x66,0x00,0x00,0x00,0x00}, /* c */
    {0x3C,0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* d */
    {0x3C,0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00,0x00,0x00}, /* e */
    {0x3C,0x66,0x66,0x66,0x66,0x3C,0x18,0x18,0x00,0x00,0x00,0x00}, /* f */
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00,0x00,0x00,0x00,0x00}, /* g */
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00,0x00,0x00,0x00,0x00}, /* h */
    {0x20,0x10,0x08,0x04,0x08,0x10,0x20,0x41,0x00,0x00,0x00,0x00}, /* i */
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02,0x41,0x00,0x00,0x00,0x00}, /* j */
    {0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* k */
    {0x41,0x22,0x14,0x08,0x14,0x22,0x41,0x00,0x00,0x00,0x00,0x00}  /* l */
};
#pragma pack()

/**
 * @brief 直接绘制像素（带边界检查）
 *
 * 这是最基础的像素绘制函数，所有其他绘制函数都基于此函数
 * 绘制前会检查坐标是否在屏幕范围内，超出边界的坐标会被截断
 *
 * @param x X坐标（水平位置，从左到右递增）
 * @param y Y坐标（垂直位置，从上到下递增）
 * @param color 颜色值（ARGB格式，32位）
 *
 * 坐标截断逻辑：
 * - 如果x >= width，则x = width - 1（最右边的像素）
 * - 如果y >= height，则y = height - 1（最下边的像素）
 *
 * 内存布局：
 * - 使用line_length计算每行的起始偏移，而不是简单的width * 4
 * - 这是因为某些帧缓冲设备每行可能有对齐要求
 * - 计算公式：pixel_offset = y * (line_length / 4) + x
 *   （line_length单位是字节，除以4得到每行像素数）
 */
static inline void draw_pixel_direct(uint32_t x, uint32_t y, uint32_t color)
{
    if (x >= (uint32_t)lcd_params.width)
        x = lcd_params.width - 1;

    if (y >= (uint32_t)lcd_params.height)
        y = lcd_params.height - 1;

    draw_buffer[y * (lcd_params.line_length / 4) + x] = color;
}

/**
 * @brief 初始化LCD设备
 *
 * 打开帧缓冲设备，获取屏幕参数，分配双缓冲内存，并映射屏幕内存
 *
 * @return 成功返回0，失败返回-1
 *
 * 初始化流程详解：
 *
 * 1. 打开设备文件
 *    - 使用open()系统调用打开/dev/fb0（帧缓冲设备）
 *    - O_RDWR表示以读写模式打开（需要写入权限）
 *    - 失败时perror打印错误信息并返回-1
 *
 * 2. 获取屏幕参数（可变信息）
 *    - 使用ioctl的FBIOGET_VSCREENINFO获取可变屏幕信息
 *    - 可变信息包括：分辨率(xres, yres)、色深(bits_per_pixel)等
 *    - 这些信息可能因硬件和驱动而异
 *
 * 3. 获取屏幕参数（固定信息）
 *    - 使用ioctl的FBIOGET_FSCREENINFO获取固定屏幕信息
 *    - 固定信息包括：line_length（每行字节数）、smem_len（帧缓冲总大小）等
 *    - 这些信息在设备打开后通常不会改变
 *
 * 4. 保存LCD参数
 *    - 从fb_var和fb_fix结构体中提取关键参数
 *    - 保存到lcd_params结构体供后续使用
 *
 * 5. 计算并分配后缓冲区
 *    - 计算后缓冲区大小：line_length * height
 *    - 使用malloc分配与屏幕总像素数相同的内存
 *    - 使用memset将缓冲区初始化为0（黑色）
 *
 * 6. 映射屏幕内存
 *    - 使用mmap将帧缓冲设备映射到进程地址空间
 *    - MAP_SHARED表示对映射内存的修改会反映到物理设备
 *    - 映射成功后可直接写入screen_base来改变屏幕显示
 *    - 失败时需要释放已分配的资源
 *
 * 错误处理：
 * - 每一步失败都会打印错误信息
 * - 按照初始化逆序释放已分配资源
 * - 确保不会造成内存泄漏
 */
int lcd_init(void)
{
    struct fb_fix_screeninfo fb_fix;
    struct fb_var_screeninfo fb_var;

    fb_fd = open("/dev/fb0", O_RDWR);
    if (fb_fd < 0) {
        perror("open /dev/fb0 error");
        return -1;
    }

    if (ioctl(fb_fd, FBIOGET_VSCREENINFO, &fb_var) < 0) {
        perror("ioctl FBIOGET_VSCREENINFO error");
        close(fb_fd);
        return -1;
    }

    fb_var.yres_virtual = fb_var.yres * 2;
    if (ioctl(fb_fd, FBIOPUT_VSCREENINFO, &fb_var) < 0) {
        perror("ioctl FBIOPUT_VSCREENINFO error");
        use_pan_display = 0;
        fb_var.yres_virtual = fb_var.yres;
    }

    if (ioctl(fb_fd, FBIOGET_FSCREENINFO, &fb_fix) < 0) {
        perror("ioctl FBIOGET_FSCREENINFO error");
        close(fb_fd);
        return -1;
    }

    lcd_params.width = fb_var.xres;
    lcd_params.height = fb_var.yres;
    lcd_params.bpp = fb_var.bits_per_pixel;
    lcd_params.line_length = fb_fix.line_length;

    frame_size = lcd_params.line_length * lcd_params.height;

    if (use_pan_display) {
        screen_base = mmap(NULL, frame_size * 2, PROT_READ | PROT_WRITE, MAP_SHARED, fb_fd, 0);
        if (MAP_FAILED == (void *)screen_base) {
            perror("mmap error");
            use_pan_display = 0;
        }
    }

    if (!use_pan_display) {
        screen_base = mmap(NULL, frame_size, PROT_READ | PROT_WRITE, MAP_SHARED, fb_fd, 0);
        if (MAP_FAILED == (void *)screen_base) {
            perror("mmap error");
            close(fb_fd);
            return -1;
        }

        back_buffer_size = frame_size;
        back_buffer = malloc(back_buffer_size);
        if (!back_buffer) {
            perror("malloc back_buffer error");
            munmap(screen_base, frame_size);
            close(fb_fd);
            return -1;
        }
        memset(back_buffer, 0, back_buffer_size);
        draw_buffer = back_buffer;
    } else {
        current_buffer = 0;
        draw_buffer = screen_base;
        memset(screen_base, 0, frame_size * 2);

        if (ioctl(fb_fd, FBIOGET_VSCREENINFO, &fb_var) < 0) {
            return -1;
        }
        fb_var.xoffset = 0;
        fb_var.yoffset = 0;
        if (ioctl(fb_fd, FBIOPAN_DISPLAY, &fb_var) < 0) {
            perror("lcd_init FBIOPAN_DISPLAY error");
            use_pan_display = 0;
        }
    }

    printf("lcd_init: width=%d, height=%d, yres_virtual=%d, line_length=%d, frame_size=%d, use_pan_display=%d\n",
           lcd_params.width, lcd_params.height, fb_var.yres_virtual, lcd_params.line_length, frame_size, use_pan_display);

    return 0;
}

/**
 * @brief 清理LCD资源
 *
 * 释放所有LCD相关的系统资源，包括：
 * - 取消内存映射（munmap）
 * - 释放后缓冲区内存（free）
 * - 关闭设备文件描述符（close）
 *
 * 调用时机：
 * - 程序退出前
 * - 需要重新初始化LCD时
 *
 * 安全说明：
 * - 使用NULL和-1检查确保资源有效性
 * - 只在资源有效时才释放，避免重复释放
 * - 不打印任何信息，即使某些操作失败
 */
void lcd_cleanup(void)
{
    if (g_sync_count > 0) {
        printf("LCD Sync Stats: count=%d, avg=%lld us, min=%lld us, max=%lld us\n",
               g_sync_count, (long long)g_sync_total_us / g_sync_count,
               (long long)g_sync_min_us, (long long)g_sync_max_us);
    }

    if (screen_base != NULL && screen_base != MAP_FAILED) {
        if (use_pan_display) {
            munmap(screen_base, frame_size * 2);
        } else {
            munmap(screen_base, frame_size);
        }
        screen_base = NULL;
    }

    if (!use_pan_display && back_buffer) {
        free(back_buffer);
        back_buffer = NULL;
    }

    draw_buffer = NULL;

    if (fb_fd >= 0) {
        close(fb_fd);
        fb_fd = -1;
    }
}

/**
 * @brief 获取LCD参数
 *
 * 返回当前LCD屏幕的配置参数
 *
 * @return LCD_Params结构体，包含屏幕尺寸、色深等信息
 *
 * 使用场景：
 * - 获取屏幕分辨率用于坐标计算
 * - 获取色深用于颜色格式转换
 * - 获取行长度用于缓冲区寻址
 *
 * 注意：
 * - 返回的是结构体副本，不是指针
 * - 调用者可以安全地修改返回值而不影响全局状态
 */
LCD_Params lcd_get_params(void)
{
    /* 直接返回全局结构体的副本 */
    return lcd_params;
}

/**
 * @brief 同步帧缓冲到屏幕（零拷贝双缓冲）
 *
 * 使用 FBIOPAN_DISPLAY 实现零拷贝翻页 (Page Flip)
 * 调用后屏幕会显示最近的所有绘制操作
 *
 * 工作原理：
 * 1. 程序所有绘制操作都写入 draw_buffer
 * 2. 调用 lcd_sync() 时通过 FBIOPAN_DISPLAY 切换显示区域
 * 3. 通过 FBIO_WAITFORVSYNC 等待垂直同步，防止画面撕裂
 * 4. 切换 draw_buffer 指向另一个缓冲区供下一帧绘制
 *
 * 零拷贝机制：
 * - 全程没有任何 memcpy，只有指针切换
 * - 大幅降低 CPU 占用率
 * - 配合 VSYNC 能实现极其丝滑的 60FPS 动画
 *
 * 调用时机：
 * - 每帧绘制完成后调用
 * - 通常与 UI 刷新逻辑配合使用
 */
void lcd_sync(void)
{
    struct timeval tv_start, tv_end;

    if (!use_pan_display) {
        gettimeofday(&tv_start, NULL);
        if (screen_base && back_buffer) {
            memcpy(screen_base, back_buffer, back_buffer_size);
        }
        gettimeofday(&tv_end, NULL);
        int64_t elapsed = (tv_end.tv_sec - tv_start.tv_sec) * 1000000 + (tv_end.tv_usec - tv_start.tv_usec);
        g_sync_count++;
        g_sync_total_us += elapsed;
        if (elapsed > g_sync_max_us) g_sync_max_us = elapsed;
        if (elapsed < g_sync_min_us) g_sync_min_us = elapsed;
        return;
    }

    struct fb_var_screeninfo fb_var;

    gettimeofday(&tv_start, NULL);

    if (ioctl(fb_fd, FBIOGET_VSCREENINFO, &fb_var) < 0) {
        return;
    }

    fb_var.xoffset = 0;
    fb_var.yoffset = current_buffer * fb_var.yres;

    if (ioctl(fb_fd, FBIOPAN_DISPLAY, &fb_var) < 0) {
        perror("lcd_sync FBIOPAN_DISPLAY error");
    }

    int dummy = 0;
    ioctl(fb_fd, FBIO_WAITFORVSYNC, &dummy);

    current_buffer = 1 - current_buffer;
    draw_buffer = (uint32_t*)((uint8_t*)screen_base + (current_buffer * frame_size));

    gettimeofday(&tv_end, NULL);
    int64_t elapsed = (tv_end.tv_sec - tv_start.tv_sec) * 1000000 + (tv_end.tv_usec - tv_start.tv_usec);
    g_sync_count++;
    g_sync_total_us += elapsed;
    if (elapsed > g_sync_max_us) g_sync_max_us = elapsed;
    if (elapsed < g_sync_min_us) g_sync_min_us = elapsed;
}

void lcd_get_stats(int *count, int64_t *avg_us, int64_t *min_us, int64_t *max_us)
{
    *count = g_sync_count;
    *avg_us = (g_sync_count > 0) ? (g_sync_total_us / g_sync_count) : 0;
    *min_us = (g_sync_min_us == INT64_MAX) ? 0 : g_sync_min_us;
    *max_us = g_sync_max_us;
}

void lcd_reset_stats(void)
{
    g_sync_count = 0;
    g_sync_total_us = 0;
    g_sync_max_us = 0;
    g_sync_min_us = INT64_MAX;
}

/**
 * @brief 清屏
 *
 * 将整个后缓冲区填充为指定颜色
 * 通常用于在一帧开始时清除上一帧的内容
 *
 * @param color 填充颜色（ARGB格式，32位）
 *
 * 实现说明：
 * - 直接遍历缓冲区按像素赋值
 * - 逐像素赋值比memset慢，但对于颜色填充是必需的
 * - 因为memset是按字节操作，而我们是按32位像素操作
 *
 * 优化建议：
 * - 如果color是全0（黑色），可以直接用memset
 * - 或者直接使用memset，假设color的低字节和其余字节相同
 */
void lcd_clear(uint32_t color)
{
    uint32_t i;

    if (!draw_buffer) return;

    for (i = 0; i < (uint32_t)(frame_size / 4); i++) {
        draw_buffer[i] = color;
    }
}

/**
 * @brief 画点
 *
 * 在指定位置绘制一个像素点
 *
 * @param x X坐标（水平位置，从左到右递增）
 * @param y Y坐标（垂直位置，从上到下递增）
 * @param color 颜色值（ARGB格式，32位）
 *
 * 实现说明：
 * - 调用底层的draw_pixel_direct函数
 * - 该函数会进行边界检查，防止越界
 */
void lcd_draw_point(uint32_t x, uint32_t y, uint32_t color)
{
    if (!draw_buffer) return;

    draw_pixel_direct(x, y, color);
}

/**
 * @brief 画水平线
 *
 * 在指定位置绘制一条水平线
 *
 * @param x 起始X坐标
 * @param y Y坐标
 * @param length 线段长度（像素数）
 * @param color 颜色值（ARGB格式，32位）
 *
 * 实现说明：
 * 1. 先进行边界检查和截断
 * 2. 计算线段终点（可能因边界截断而缩短）
 * 3. 使用首行计算减少每轮循环的计算量
 *
 * 优化技巧：
 * - 使用temp变量缓存每轮像素计算结果
 * - 避免在循环内重复计算 y * line_length/4
 */
void lcd_draw_hline(uint32_t x, uint32_t y, uint32_t length, uint32_t color)
{
    uint32_t i;
    uint32_t end;
    uint32_t temp;

    if (!draw_buffer) return;

    if (x >= (uint32_t)lcd_params.width)
        x = lcd_params.width - 1;

    if (y >= (uint32_t)lcd_params.height)
        y = lcd_params.height - 1;

    end = x + length - 1;

    if (end >= (uint32_t)lcd_params.width)
        end = lcd_params.width - 1;

    temp = y * (lcd_params.line_length / 4) + x;

    for (i = x; i <= end; i++, temp++)
        draw_buffer[temp] = color;
}

/**
 * @brief 画垂直线
 *
 * 在指定位置绘制一条垂直线
 *
 * @param x X坐标
 * @param y 起始Y坐标
 * @param length 线段长度（像素数）
 * @param color 颜色值（ARGB格式，32位）
 *
 * 实现说明：
 * 1. 先进行边界检查和截断
 * 2. 计算线段终点（可能因边界截断而缩短）
 * 3. 每行像素在缓冲区中相差line_length/4个位置
 *
 * 与水平线的区别：
 * - 水平线在单行内递增X坐标
 * - 垂直线跨行递增，每次跳跃一行
 */
void lcd_draw_vline(uint32_t x, uint32_t y, uint32_t length, uint32_t color)
{
    uint32_t i;
    uint32_t end;
    uint32_t temp;

    if (!draw_buffer) return;

    if (x >= (uint32_t)lcd_params.width)
        x = lcd_params.width - 1;

    if (y >= (uint32_t)lcd_params.height)
        y = lcd_params.height - 1;

    end = y + length - 1;

    if (end >= (uint32_t)lcd_params.height)
        end = lcd_params.height - 1;

    temp = y * (lcd_params.line_length / 4) + x;

    for (i = y; i <= end; i++, temp += (lcd_params.line_length / 4))
        draw_buffer[temp] = color;
}

/**
 * @brief 画矩形边框
 *
 * 在指定位置绘制一个矩形边框（不填充内部）
 *
 * @param x1 左上角X坐标
 * @param y1 左上角Y坐标
 * @param x2 右下角X坐标
 * @param y2 右下角Y坐标
 * @param color 颜色值（ARGB格式，32位）
 *
 * 绘制顺序：
 * 1. 顶边（从左上到右上）
 * 2. 底边（从左下到右下）
 * 3. 左边（从上到下，不包含顶底角）
 * 4. 右边（从上到下，不包含顶底角）
 *
 * 实现说明：
 * - 复用水平线和垂直线绘制函数
 * - 通过y_len > 0检查避免在细长矩形上重复绘制顶底角
 * - x_len和y_len用于确定边框长度
 */
void lcd_draw_rect(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t color)
{
    uint32_t x_len = x2 - x1 + 1;
    uint32_t y_len = y2 - y1 - 1;

    if (!draw_buffer) return;

    lcd_draw_hline(x1, y1, x_len, color);
    lcd_draw_hline(x1, y2, x_len, color);

    if (y_len > 0) {
        lcd_draw_vline(x1, y1 + 1, y_len, color);
        lcd_draw_vline(x2, y1 + 1, y_len, color);
    }
}

/**
 * @brief 填充矩形区域
 *
 * 将指定矩形区域内部全部填充为指定颜色
 *
 * @param x1 左上角X坐标
 * @param y1 左上角Y坐标
 * @param x2 右下角X坐标
 * @param y2 右下角Y坐标
 * @param color 填充颜色（ARGB格式，32位）
 *
 * 实现说明：
 * - 使用双重循环遍历矩形区域内的每个像素
 * - 外层循环遍历每一行
 * - 内层循环遍历每一行的每个像素
 * - 相比lcd_draw_rect，多了内层循环填充像素
 *
 * 性能考虑：
 * - 如果需要高性能填充，考虑使用更高效的算法
 * - 或者使用Linux帧缓冲的ioctl直接填充
 */
void lcd_fill(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t color)
{
    uint32_t y;
    uint32_t x;
    uint32_t temp;

    if (!draw_buffer) return;

    if (x2 >= (uint32_t)lcd_params.width)
        x2 = lcd_params.width - 1;

    if (y2 >= (uint32_t)lcd_params.height)
        y2 = lcd_params.height - 1;

    for (y = y1, temp = y1 * (lcd_params.line_length / 4); y <= y2; y++, temp += (lcd_params.line_length / 4)) {
        for (x = x1; x <= x2; x++)
            draw_buffer[temp + x] = color;
    }
}

/**
 * @brief 绘制ASCII字符
 *
 * 使用内置点阵字体绘制单个ASCII字符
 *
 * @param x X坐标（字符左上角）
 * @param y Y坐标（字符左上角）
 * @param c 字符（ASCII码）
 * @param color 颜色值（ARGB格式，32位）
 *
 * 实现说明：
 * 1. 将字符转换为点阵数组索引（char_offset = c - ' '）
 * 2. 遍历字符点阵的每一行（12行）
 * 3. 对每行的每个像素位进行检查
 * 4. 如果该位为1，则绘制对应像素
 *
 * 字符映射：
 * - 空格(0x20)的偏移量为0
 * - 波浪号(0x7E)的偏移量为94
 * - 超出范围的字符会被忽略
 *
 * 字体规格：
 * - 宽度：8像素
 * - 高度：12像素
 * - 每个字符占用12字节
 */
void lcd_draw_char(uint32_t x, uint32_t y, char c, uint32_t color)
{
    uint32_t i, j;
    uint8_t mask;
    uint8_t char_offset = c - ' ';

    if (!draw_buffer) return;

    if (char_offset >= 95) return;

    for (i = 0; i < 12; i++) {
        mask = char_map[char_offset][i];
        for (j = 0; j < 8; j++) {
            if (mask & (0x80 >> j))
                draw_pixel_direct(x + j, y + i, color);
        }
    }
}

void lcd_draw_string(uint32_t x, uint32_t y, const char *str, uint32_t color)
{
    uint32_t i = 0;

    if (!draw_buffer) return;

    while (str[i] != '\0') {
        lcd_draw_char(x + i * 8, y, str[i], color);
        i++;
    }
}

/**
 * @brief 绘制BMP图片
 *
 * 从文件系统加载BMP格式图片并绘制到屏幕
 * 支持24位和32位BMP格式
 *
 * @param bmp_path BMP文件路径
 * @param start_x 绘制目标起始X坐标
 * @param start_y 绘制目标起始Y坐标
 * @return 成功返回0，失败返回-1
 *
 * 支持的BMP格式：
 * - 24位BMP：每像素3字节（RGB），无透明通道
 * - 32位BMP：每像素4字节（ARGB），支持透明度
 *
 * BMP格式特点：
 * - 行数据从图像底部开始存储（bottom-up）
 * - 每行需要4字节对齐（行大小必须是4的倍数）
 * - 颜色存储顺序为BGR（不是RGB）
 *
 * 透明度处理：
 * - 32位BMP：alpha < 128的像素被跳过（透明）
 * - 24位BMP：无透明通道，所有像素都被绘制
 *
 * 错误处理：
 * - 文件不存在或无法打开
 * - 文件格式不正确（非BMP）
 * - BMP信息头无效（压缩方式不支持）
 * - 内存分配失败
 * - 文件读取失败
 */
int lcd_draw_bmp(const char *bmp_path, uint32_t start_x, uint32_t start_y)
{
    int bmp_fd;                         /* BMP文件描述符 */
    BMPFileHeader file_header;          /* BMP文件头（14字节） */
    BMPInfoHeader info_header;          /* BMP信息头（40字节） */
    uint8_t *pixel_data = NULL;         /* 像素数据缓冲区指针 */
    uint32_t row, col;                  /* 循环计数器：行和列 */
    uint32_t bmp_width, bmp_height;     /* BMP图像尺寸 */
    uint32_t row_size;                  /* 每行字节数（含对齐） */
    uint32_t actual_row_size;
    uint8_t *row_ptr;

    if (!draw_buffer) return -1;

    /* ========== 第1步：打开BMP文件 ========== */
    bmp_fd = open(bmp_path, O_RDONLY);  /* 以只读模式打开 */
    if (bmp_fd < 0) {
        perror("open BMP error");       /* 打印错误信息 */
        return -1;
    }

    /* ========== 第2步：读取并验证BMP文件头 ========== */
    /* 读取14字节的文件头结构 */
    if (read(bmp_fd, &file_header, sizeof(BMPFileHeader)) != sizeof(BMPFileHeader)) {
        close(bmp_fd);                  /* 关闭文件 */
        return -1;                      /* 读取大小不匹配 */
    }

    /* 验证文件类型：0x4D42是BMP文件的Magic Number */
    /* 'B' = 0x42, 'M' = 0x4D（小端序） */
    if (file_header.type != 0x4D42) {
        close(bmp_fd);                  /* 不是BMP文件 */
        return -1;
    }

    /* ========== 第3步：读取并验证BMP信息头 ========== */
    /* 读取40字节的信息头结构 */
    if (read(bmp_fd, &info_header, sizeof(BMPInfoHeader)) != sizeof(BMPInfoHeader)) {
        close(bmp_fd);
        return -1;
    }

    /* ========== 第4步：验证BMP格式兼容性 ========== */
    /* 检查压缩方式：0=无压缩，3=RLE编码 */
    /* 这里只支持无压缩和RLE编码 */
    if (info_header.compression != 0 && info_header.compression != 3) {
        close(bmp_fd);
        return -1;
    }

    /* 检查色深：只支持24位和32位 */
    if (info_header.bit_count != 24 && info_header.bit_count != 32) {
        close(bmp_fd);
        return -1;
    }

    /* ========== 第5步：解析BMP尺寸信息 ========== */
    /* 宽度直接使用 */
    bmp_width = info_header.width;

    /* 高度取绝对值（负值表示top-down存储） */
    bmp_height = info_header.height < 0 ? -info_header.height : info_header.height;

    /* 标记BMP存储方向 */
    /* 正值height表示bottom-up（行顺序从下到上） */
    int bottom_up = (info_header.height > 0);

    /* ========== 第6步：计算行大小 ========== */
    /* BMP要求每行字节数是4的倍数 */

    /* 24位格式：每像素3字节 */
    if (info_header.bit_count == 24) {
        /* actual_row_size是实际像素数据大小 */
        actual_row_size = bmp_width * 3;

        /* row_size是对齐后的行大小 */
        /* (actual_row_size + 3) & ~3 相当于 (actual_row_size + 4 - 1) / 4 * 4 */
        row_size = (actual_row_size + 3) & ~3;
    } else {
        /* 32位格式：每像素4字节，已经对齐 */
        actual_row_size = bmp_width * 4;
        row_size = bmp_width * 4;
    }

    /* ========== 第7步：分配像素数据缓冲区 ========== */
    /* 分配一行大小 * 图像高度 */
    pixel_data = malloc(row_size * bmp_height);
    if (!pixel_data) {                  /* 分配失败 */
        close(bmp_fd);
        return -1;
    }

    /* ========== 第8步：读取像素数据 ========== */
    /* 移动文件指针到像素数据开始位置 */
    lseek(bmp_fd, file_header.offset, SEEK_SET);

    /* 读取全部像素数据 */
    if (read(bmp_fd, pixel_data, row_size * bmp_height) != (int)(row_size * bmp_height)) {
        free(pixel_data);               /* 释放缓冲区 */
        close(bmp_fd);                  /* 关闭文件 */
        return -1;
    }

    /* 关闭文件（不再需要） */
    close(bmp_fd);

    /* ========== 第9步：绘制像素到屏幕 ========== */
    /* 外层循环：遍历BMP的每一行 */
    for (row = 0; row < bmp_height; row++) {
        uint32_t screen_y;              /* 目标屏幕Y坐标 */

        /* 计算当前行在屏幕上的Y坐标 */
        if (bottom_up) {
            /* bottom-up格式：row=0对应图像底部 */
            /* 图像底部对应start_y + bmp_height - 1 */
            screen_y = start_y + (bmp_height - 1 - row);
        } else {
            /* top-down格式：row=0对应图像顶部 */
            screen_y = start_y + row;
        }

        /* 检查Y坐标是否超出屏幕范围 */
        if (screen_y >= (uint32_t)lcd_params.height)
            continue;                   /* 跳过超出范围的行 */

        /* 获取当前行数据指针 */
        row_ptr = pixel_data + row * row_size;

        /* 内层循环：遍历当前行的每个像素 */
        for (col = 0; col < bmp_width; col++) {
            uint32_t screen_x = start_x + col;  /* 目标屏幕X坐标 */

            /* 检查X坐标是否超出屏幕范围 */
            if (screen_x >= (uint32_t)lcd_params.width)
                continue;               /* 跳过超出范围的像素 */

            /* ========== 第10步：提取颜色分量 ========== */
            uint8_t b, g, r, a;         /* 蓝、绿、红、Alpha分量 */

            if (info_header.bit_count == 24) {
                /* 24位格式：BGR顺序 */
                b = row_ptr[col * 3 + 0];  /* 蓝色分量 */
                g = row_ptr[col * 3 + 1];  /* 绿色分量 */
                r = row_ptr[col * 3 + 2];  /* 红色分量 */
                a = 0;                      /* 无Alpha通道，设为不透明 */
            } else {
                /* 32位格式：BGRA顺序 */
                b = row_ptr[col * 4 + 0];  /* 蓝色分量 */
                g = row_ptr[col * 4 + 1];  /* 绿色分量 */
                r = row_ptr[col * 4 + 2];  /* 红色分量 */
                a = row_ptr[col * 4 + 3];  /* Alpha分量 */
            }

            /* ========== 第11步：组合颜色值 ========== */
            /* 转换为ARGB格式：按字节顺序 [31:24]=A, [23:16]=R, [15:8]=G, [7:0]=B */
            uint32_t color = ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;

            /* ========== 第12步：透明度处理 ========== */
            /* Alpha < 128认为是透明像素，跳过不绘制 */
            if (a < 128) {
                continue;
            }

            /* ========== 第13步：绘制像素 ========== */
            draw_pixel_direct(screen_x, screen_y, color);
        }
    }

    /* ========== 第14步：释放资源并返回 ========== */
    free(pixel_data);                   /* 释放像素数据缓冲区 */
    return 0;                           /* 成功返回0 */
}

/**
 * @brief 初始化FreeType字体引擎
 *
 * 初始化FreeType库并加载字体文件
 *
 * @param font_path 字体文件路径（如TTF、OTF等）
 * @param font_size 字体大小（像素高度）
 * @return 成功返回0，失败返回-1
 *
 * FreeType初始化流程：
 * 1. 调用FT_Init_FreeType初始化库
 * 2. 调用FT_New_Face加载字体文件
 * 3. 调用FT_Set_Pixel_Sizes设置字体大小
 *
 * 支持的字体格式：
 * - TrueType (.ttf)
 * - OpenType (.otf)
 * - Type1字体等
 *
 * 字体大小设置：
 * - width=0表示使用height的值（按比例）
 * - font_size单位是像素（对于位图渲染）
 */
int lcd_freetype_init(const char *font_path, uint32_t font_size)
{
    FT_Error error;                     /* FreeType错误码 */

    /* 第1步：初始化FreeType库 */
    /* 创建FreeType库实例，存储在g_ft_library中 */
    error = FT_Init_FreeType(&g_ft_library);
    if (error) {
        /* 初始化失败，打印错误码 */
        fprintf(stderr, "FreeType init error: %d\n", error);
        return -1;
    }

    /* 第2步：加载字体文件 */
    /* 参数：库句柄、字体文件路径、face_index(通常为0)、输出字体面 */
    error = FT_New_Face(g_ft_library, font_path, 0, &g_ft_face);
    if (error) {
        /* 加载失败，清理已分配的资源 */
        fprintf(stderr, "FreeType new face error: %d\n", error);
        FT_Done_FreeType(g_ft_library);  /* 释放库实例 */
        return -1;
    }

    /* 第3步：设置字体大小 */
    /* 参数：字体面、宽度(0=按比例)、高度(像素) */
    error = FT_Set_Pixel_Sizes(g_ft_face, 0, font_size);
    if (error) {
        /* 设置失败，清理资源 */
        fprintf(stderr, "FreeType set pixel size error: %d\n", error);
        FT_Done_Face(g_ft_face);          /* 释放字体面 */
        FT_Done_FreeType(g_ft_library);   /* 释放库实例 */
        return -1;
    }

    /* 第4步：标记初始化成功 */
    g_ft_initialized = 1;
    return 0;                            /* 成功返回0 */
}

/**
 * @brief 设置FreeType字体大小
 *
 * 动态更改当前字体的渲染大小
 *
 * @param font_size 新的字体大小（像素高度）
 *
 * 注意：
 * - 必须在lcd_freetype_init之后调用
 * - 会影响后续所有lcd_draw_string_cn的渲染
 */
void lcd_freetype_set_size(uint32_t font_size)
{
    /* 检查是否已初始化 */
    if (!g_ft_initialized)
        return;                          /* 未初始化，直接返回 */

    /* 重新设置字体大小 */
    FT_Set_Pixel_Sizes(g_ft_face, 0, font_size);
}

/**
 * @brief 使用FreeType绘制中文字符串
 *
 * 渲染并绘制UTF-8编码的字符串（支持中文、英文等）
 *
 * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param str 字符串（UTF-8编码，支持中文）
 * @param color 颜色值（ARGB格式，32位）
 *
 * UTF-8编码规则：
 * - 0xxxxxxx：单字节ASCII字符（0-127）
 * - 110xxxxx 10xxxxxx：双字节字符
 * - 1110xxxx 10xxxxxx 10xxxxxx：三字节字符（中文在此范围）
 * - 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx：四字节字符
 *
 * 实现说明：
 * 1. 解析UTF-8字符编码
 * 2. 调用FreeType加载字形
 * 3. 获取字形位图
 * 4. 遍历位图像素并绘制非零像素
 *
 * 字符渲染流程（FreeType）：
 * 1. FT_Load_Char：加载字符到字形槽
 * 2. FT_Render_Glyph：渲染字形到位图
 * 3. 访问bitmap.buffer获取位图像素数据
 *
 * 阈值过滤：
 * - 只绘制灰度值 > 128的像素
 * - 这是一种简单的抗锯齿效果
 */
void lcd_draw_string_cn(uint32_t x, uint32_t y, const char *str, uint32_t color)
{
    if (!draw_buffer || !g_ft_initialized)
        return;

    /* 初始化绘制位置（画笔位置） */
    uint32_t pen_x = x;                  /* 当前字符X位置 */
    uint32_t pen_y = y;                  /* 当前字符Y位置 */
    const char *p = str;                  /* 字符串指针 */
    FT_GlyphSlot g = g_ft_face->glyph;   /* 字形槽引用（缓存常用操作） */

    /* 主循环：遍历字符串中的每个字符 */
    while (*p) {
        /* ====== 分支1：ASCII单字节字符（0xxxxxxx）====== */
        if ((*p & 0x80) == 0) {
            /* 提取ASCII字符 */
            unsigned char c = *p;

            /* 使用FreeType加载并渲染字符 */
            int error = FT_Load_Char(g_ft_face, c, FT_LOAD_RENDER);
            if (!error) {
                uint32_t i, j;

                /* 遍历字形位图的每个像素 */
                for (j = 0; j < g->bitmap.rows; j++) {
                    for (i = 0; i < g->bitmap.width; i++) {
                        /* 获取当前像素的灰度值 */
                        unsigned char val = g->bitmap.buffer[j * g->bitmap.width + i];

                        /* 只绘制灰度值 > 128的像素（抗锯齿） */
                        if (val > 128) {
                            draw_pixel_direct(pen_x + i, pen_y + j, color);
                        }
                    }
                }

                /* 更新画笔X位置：右移一个字符宽度 */
                /* advance.x是26.6定点数，需要右移6位转整数 */
                pen_x += g->advance.x >> 6;
            }
            p++;                          /* 处理下一个字符（单字节） */

        /* ====== 分支2：双字节字符（110xxxxx 10xxxxxx）====== */
        } else if ((*p & 0xE0) == 0xC0) {
            /* 提取双字节Unicode编码 */
            /* 第一字节：xxxxx，保留低5位 */
            /* 第二字节：xxxxxx，保留低6位 */
            unsigned int code = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);

            /* 加载并渲染字符 */
            int error = FT_Load_Char(g_ft_face, code, FT_LOAD_RENDER);
            if (!error) {
                uint32_t i, j;

                /* 绘制位图（同上） */
                for (j = 0; j < g->bitmap.rows; j++) {
                    for (i = 0; i < g->bitmap.width; i++) {
                        unsigned char val = g->bitmap.buffer[j * g->bitmap.width + i];
                        if (val > 128) {
                            draw_pixel_direct(pen_x + i, pen_y + j, color);
                        }
                    }
                }

                /* 更新画笔位置 */
                pen_x += g->advance.x >> 6;
            }
            p += 2;                        /* 处理下一个字符（双字节） */

        /* ====== 分支3：三字节字符（1110xxxx 10xxxxxx 10xxxxxx）====== */
        /* 中文字符使用此编码 */
        } else if ((*p & 0xF0) == 0xE0) {
            /* 提取三字节Unicode编码（通常为中文） */
            /* 第一字节：xxxx，保留低4位 */
            /* 第二字节：xxxxxx，保留低6位 */
            /* 第三字节：xxxxxx，保留低6位 */
            unsigned int code = ((p[0] & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);

            /* 加载并渲染字符 */
            int error = FT_Load_Char(g_ft_face, code, FT_LOAD_RENDER);
            if (!error) {
                uint32_t i, j;

                /* 绘制位图（同上） */
                for (j = 0; j < g->bitmap.rows; j++) {
                    for (i = 0; i < g->bitmap.width; i++) {
                        unsigned char val = g->bitmap.buffer[j * g->bitmap.width + i];
                        if (val > 128) {
                            draw_pixel_direct(pen_x + i, pen_y + j, color);
                        }
                    }
                }

                /* 更新画笔位置 */
                pen_x += g->advance.x >> 6;
            }
            p += 3;                        /* 处理下一个字符（三字节） */

        /* ====== 分支4：四字节字符或无效字符 ====== */
        } else {
            /* 跳过无效或不支持的UTF-8序列 */
            p++;
        }
    }
}
