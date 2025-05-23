/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ProcessManger
*/

#ifndef PROCESSMANGER_HPP_
#define PROCESSMANGER_HPP_

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdexcept>
#include <vector>


class ProcessManager {
    public:
        struct Process {
            pid_t pid;
        };
    
        template <typename Function>
        void forkProcess(Function&& func) {
            pid_t pid = fork();
            if (pid == 0) {
                func();
                exit(0);
            } else if (pid > 0) {
                processes.push_back({ pid });
            } else {
                throw std::runtime_error("fork failed");
            }
        }
    
        void waitAll() {
            for (const auto& proc : processes) {
                waitpid(proc.pid, nullptr, 0);
            }
            processes.clear();
        }
    
        const std::vector<Process>& getProcesses() const { return processes; }
    
    private:
        std::vector<Process> processes;
    };


#endif /* !PROCESSMANGER_HPP_ */
