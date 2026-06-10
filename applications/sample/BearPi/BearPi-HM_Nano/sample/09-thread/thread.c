#include <stdio.h>
#include <unistd.h>

#include "ohos_init.h"
#include "cmsis_os2.h"

void producer_thread(void *arg) {
    (void)arg;
    while(1) {
        /*生产者线程，打印信息，证明生产者线程正在被执行*/
        printf("[producer_thread]%s produces a product.\r\n", osThreadGetName(osThreadGetId()));
        /*延时40毫秒*/
        osDelay(4);
    }
}

void consumer_thread(void *arg) {
    (void)arg;
    while(1){
        /*消费者线程，打印信息，证明消费者线程正在被执行*/
        printf("[consumer_thread]%s consumes a product.\r\n", osThreadGetName(osThreadGetId()));
        /*延时30毫秒*/
        osDelay(3);
    }
}
/*函数newThread统一对创建新的线程进行封装*/
osThreadId_t newThread(char *name, osThreadFunc_t func, void *arg) {
    osThreadAttr_t attr = {
        name, 0, NULL, 0, NULL, 1024*2, osPriorityNormal, 0, 0
    };
    osThreadId_t tid = osThreadNew(func, arg, &attr);
    if (tid == NULL) {
        printf("osThreadNew(%s) failed.\r\n", name);
    } else {
        printf("osThreadNew(%s) success, thread id: %d.\r\n", name, tid);
    }
    return tid;
}

void rtosv2_producer_consumer_main(void *arg) {
    (void)arg;

    /* 1. 创建生产者线程，取线程名字为producer1 */
    osThreadId_t ptid = newThread("producer1", producer_thread, NULL);

    /* 2. 创建消费者线程，取线程名字为consumer1 */
    osThreadId_t ctid = newThread("consumer1", consumer_thread, NULL);

    /* 3. 运行500毫秒 (注意：osDelay单位通常为tick，若系统tick为1ms则为500ms) */
    osDelay(500);

    /* 4. 终止生产者线程 */
    if (ptid != NULL) {
        osThreadTerminate(ptid);
    }

    /* 5. 终止消费者线程 */
    if (ctid != NULL) {
        osThreadTerminate(ctid);
    }
}

static void TestTask(void)
{
    osThreadAttr_t attr;

    attr.name = "rtosv2_semp_main";
    attr.attr_bits = 0U;
    attr.cb_mem = NULL;
    attr.cb_size = 0U;
    attr.stack_mem = NULL;
    attr.stack_size = 1024;
    attr.priority = osPriorityNormal;

    if (osThreadNew((osThreadFunc_t)rtosv2_producer_consumer_main, NULL, &attr) == NULL) {
        printf("[TestTask] Falied to create rtosv2_producer_consumer_main!\n");
    }
}

APP_FEATURE_INIT(TestTask);