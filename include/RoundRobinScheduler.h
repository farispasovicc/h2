//
// Created by aldin on 21/04/2025.
//

#ifndef ROUNDROBINSCHEDULER_H
#define ROUNDROBINSCHEDULER_H
#include "ProcessQueue.h"
#include <string>
// RoundRobinScheduler upravlja izvršavanjem procesa pomoću Round Robin algoritma
class RoundRobinScheduler {
private:
    ProcessQueue* processes{};             // Pointer na red procesa
    int quantum{};                          // Vremenski kvant za svaki proces
    int total_time{};                      // Ukupno vrijeme izvršavanja svih procesa
public:
    explicit RoundRobinScheduler(int quantum); // Inicijalizira scheduler sa kvantom
    ~RoundRobinScheduler();                    // Oslobađa memoriju reda procesa

    void add_process(const std::string& id, int burst_time) const;
    // Dodaje novi proces u red

    void set_quantum(int _quantum);           // Mijenja vremenski kvant
    int get_total_time() const;               // Vraća ukupno vrijeme izvršavanja
    void run();                               // Pokreće Round Robin simulaciju
};

#endif //ROUNDROBINSCHEDULER_H
