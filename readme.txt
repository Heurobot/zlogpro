zlog
1.zlog.conf 配置文件
zlog.conf 是 zlog 的核心，它决定了日志的输出格式、目的地和级别。你需要在程序启动时加载这个文件
buffer min = 2048 
buffer max = 4096
zlog 最大最小缓冲区域，超过直接写入文件，不超过使用缓冲区
reload conf period = 10  重新加载配置文件的间隔时间，配置文件修改后可以直接生效
rotate lock file = /tmp/zlog.lock 日志轮换锁文件，用于处理多个进程写入文件的操作，防止冲突
输出日志中可以包括时间、文件名、进程id、主机名、调用函数名、调用行号等  

2.设计输出的日志目录
log/
├── process
├── process1
└── process2  
3.分类器，日志的轮转规则
process1.info >"/home/ziliang/Desktop/zlog/zlogpro/log/process1/process1.log", 1MB * 0 ~ "/home/ziliang/Desktop/zlog/zlogpro/log/process1/process1.log.#s"
1MB表示到达大小之后，生成轮转文件。*n表示会在主日志中保留多少倍大小的历史日志，嵌入式写0，为了空间。  
4.创建多进程的环境 process,process1,process2
处理写文件的冲突，文件读写锁，耗时间不适用
日志轮转，减小冲突发生的可能性
无关系的进程 0 1 2  
5.输出级别的设置
zlog.conf
根据设置的级别不同只有大于等于的级别日志才能输出
“DEBUG”, “INFO”, “NOTICE”, “WARN”, "ERROR"和"FATAL"   
6.设置轮转锁文件zlog.lock
7.编译 gcc src/process.c -o process -I /usr/local/include -L /usr/local/lib -lzlog
8.常用的api:
zlog_init
zlog_get_category
zlog_info(my_logger,"进程process正在进行%d",number);
zlog_fatal(my_logger,"进程process正在进行号码",number);
zlog_fini();
