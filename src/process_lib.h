#ifndef PROCESS_LIB_H
#define PROCESS_LIB_H

#include <string>

#ifdef _WIN32
    #include <windows.h>
    // Тип для хранения идентификатора процесса в Windows
    typedef PROCESS_INFORMATION ProcessHandle;
#else
    #include <sys/types.h>
    #include <unistd.h>
    // Тип для хранения ID процесса в Linux
    typedef pid_t ProcessHandle;
#endif

class ProcessRunner {
public:
    ProcessRunner();
    ~ProcessRunner();

    bool start(const std::string& command);
    int wait();

private:
    ProcessHandle m_handle; // Хранит дескриптор/ID процесса
    bool m_started;         // Флаг, запущен ли процесс
};

#endif