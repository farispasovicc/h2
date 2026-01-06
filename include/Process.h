//
// Created by aldin on 21/04/2025.
//

#ifndef PROCESS_H
#define PROCESS_H
#include <string>
//Process predstavlja jedan program koji čeka ili se izvršava na CPU-u,
//i sadrži njegove informacije i koliko mu vremena treba.
struct Process {
    // Define id, burst_time and remaining_time
    std::string id;
    int burst_time;
    int remaining_time;
// default constructor, inicijalizira podatke na 0
    Process() : id(""), burst_time(0), remaining_time(0) {}

    Process(std::string id, int burst_time, int remaining_time)
        : id(std::move(id)), burst_time(burst_time), remaining_time(remaining_time) {}
    // Konstruktor koji inicijalizira sve podatke procesa
};

#endif //PROCESS_H
