#include<stdio.h>
#include<zlog.h>

#include <unistd.h> // 包含 sleep() 函数

// 全局变量，用于存储分类器实例
zlog_category_t *my_logger;

int main() {
    // 初始化 zlog 并加载配置文件
    int rc = zlog_init("/home/ziliang/Desktop/zlog/zlogpro/zlog.conf");
    printf("rc:%d",rc);
    if (rc) {
        printf("Failed to init zlog\n");
        return -1;
    }

    // 获取名为 "my_process" 的分类器实例
    my_logger = zlog_get_category("process");
    if (!my_logger) {
        printf("Failed to get zlog category\n");
        zlog_fini();
        return -1;
    }

    // ... 你的程序主逻辑 ...
    int number=0;

    while(1)
    {
        number++;
        zlog_info(my_logger,"进程process正在进行%d",number);
         zlog_fatal(my_logger,"进程process正在进行号码",number);
        // zlog_error(my_logger,"error号码",number);
        // zlog_fatal(my_logger,"fatal号码",number);
        

        sleep(2);
        
    }

    // 程序结束前，调用 zlog_fini() 释放资源
    zlog_fini();
    return 0;
}