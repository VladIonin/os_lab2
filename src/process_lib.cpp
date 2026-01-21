#include "process_lib.h"
#include <iostream>
#include <vector>

#ifdef _WIN32
    // Реализация для Windows

    ProcessRunner::ProcessRunner() : m_started(false) {
        ZeroMemory(&m_handle, sizeof(m_handle));
    }

    ProcessRunner::~ProcessRunner() {
        if (m_started) {
            // Закрыть дескрипторы, чтобы не было утечек ресурсов
            CloseHandle(m_handle.hProcess);
            CloseHandle(m_handle.hThread);
        }
    }

    bool ProcessRunner::start(const std::string& command) {
        STARTUPINFOA si;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);

        std::string cmdCopy = command;

        // Запуск процесса
        BOOL result = CreateProcessA(
            NULL,           // Имя приложения
            &cmdCopy[0],    // Командная строка
            NULL,           // Атрибуты безопасности процесса
            NULL,           // Атрибуты безопасности потока
            FALSE,          // Наследование дескрипторов
            0,              // Флаги создания
            NULL,           // Среда окружения
            NULL,           // Текущая директория
            &si,            // Информация о старте
            &m_handle       // Куда записать информацию о процессе
        );

        if (!result) {
            std::cerr << "Error: CreateProcess failed." << std::endl;
            return false;
        }

        m_started = true;
        return true;
    }

    int ProcessRunner::wait() {
        if (!m_started) return -1;

        WaitForSingleObject(m_handle.hProcess, INFINITE);

        DWORD exitCode = 0;
        if (GetExitCodeProcess(m_handle.hProcess, &exitCode)) {
            return static_cast<int>(exitCode);
        }
        return -1;
    }

#else
    // Реализация для Linux
    #include <sys/wait.h>
    #include <cstdlib>

    ProcessRunner::ProcessRunner() : m_handle(-1), m_started(false) {}

    ProcessRunner::~ProcessRunner() {
        // Процессы завершаются сами
    }

    bool ProcessRunner::start(const std::string& command) {
        pid_t pid = fork();

        if (pid == -1) {
            std::cerr << "Error: fork failed." << std::endl;
            return false;
        }

        if (pid == 0) {
            execl("/bin/sh", "sh", "-c", command.c_str(), (char*)NULL);
            exit(127);
        } else {
            m_handle = pid;
            m_started = true;
            return true;
        }
    }

    int ProcessRunner::wait() {
        if (!m_started) return -1;

        int status;
        // Ждем смены состояния процесса
        if (waitpid(m_handle, &status, 0) == -1) {
            return -1;
        }

        // WEXITSTATUS извлекает код возврата
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        }
        return -1;
    }

#endif