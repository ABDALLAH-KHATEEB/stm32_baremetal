/*=========================================================================
 * firmware project
 * file: system_stm32f1xx.c
 * Description: Dummy System Initialization to satisfy the linker.
 * =======================================================================*/

#include <stdint.h>

/**
 * @brief هذه دالة تهيئة النظام الافتراضية المطلوبة من ملف بدء التشغيل.
 * يتم استخدامها عادةً لتهيئة ساعة النظام والمقسّمات قبل استدعاء main.
 * في مشروع Bare-Metal، نتركها فارغة ونعتمد على RCC_InitSysClock في main.
 */
void SystemInit(void) {
    // لا تقم بأي شيء هنا، اتركها فارغة.
    // يتم تهيئة الساعة لاحقاً بواسطة RCC_InitSysClock() في main.c
}
