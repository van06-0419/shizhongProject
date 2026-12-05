#include <stdint.h>

typedef struct {
    int hours;
    int minutes;
    int seconds;
    int milliseconds;
} Time;

// ================= 全局变量（方便在 Watch 窗口实时查看） =================
Time current_time = {14, 29, 58, 0}; // 初始时间：14:29:58.000
int is_12h_format = 1;               // 0: 24小时制, 1: 12小时制
int display_hour = 0;                // 用于显示的小时数（适配12小时制）
int alarm_hour = 14;                 // 闹钟时
int alarm_minute = 30;               // 闹钟分
int alarm_flag = 0;                  // 闹钟信号：0 为未触发，1 为触发
// =========================================================================

// 1. 毫秒级延时函数（软件空循环，适合 Keil 仿真）
void delay_ms(uint32_t ms) {
    volatile uint32_t i, j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 2000; j++) { // 仿真时可根据需要调小此数值以加快步进速度
            __asm("nop");
        }
    }
}

// 2. 秒级延时函数
void delay_s(uint32_t s) {
    for (uint32_t i = 0; i < s; i++) {
        delay_ms(1000);
    }
}

int main(void) {
    int step_ms = 500; // 每次步进 500 毫秒，方便快速观察进位

    delay_s(1); // 演示调用秒级延时

    while (1) {
        // 计算 12/24 小时制显示小时数
        if (is_12h_format) {
            display_hour = current_time.hours % 12;
            if (display_hour == 0) display_hour = 12;
        } else {
            display_hour = current_time.hours;
        }

        // 检查闹钟是否触发
        if (current_time.hours == alarm_hour && current_time.minutes == alarm_minute) {
            alarm_flag = 1; // 【断点位置 1】闹钟触发瞬间
        } else {
            alarm_flag = 0; // 【断点位置 2】未触发 / 复位状态
        }

        // 时间推进
        delay_ms(step_ms);
        current_time.milliseconds += step_ms;

        // 进位逻辑
        if (current_time.milliseconds >= 1000) {
            current_time.milliseconds -= 1000;
            current_time.seconds++;
        }
        if (current_time.seconds >= 60) {
            current_time.seconds = 0;
            current_time.minutes++;
        }
        if (current_time.minutes >= 60) {
            current_time.minutes = 0;
            current_time.hours++;
        }
        if (current_time.hours >= 24) {
            current_time.hours = 0;
        }
    }
}
