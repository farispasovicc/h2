//
// Created by aldin on 21/04/2025.
//

#include "../include/RoundRobinScheduler.h"

#include <iostream>
#include <algorithm>
#include <queue>


/**
 * Your implementations below this comment.
 */
// Konstruktor: postavi quantum i pripremi listu procesa
RoundRobinScheduler::RoundRobinScheduler(const int quantum) {
    this->quantum = quantum;  // Spremam vremenski kvant (koliko max radi jedan proces u jednom krugu)
    total_time = 0;       // Ukupno vrijeme kreće od 0
    processes = new ProcessQueue();  // Pravim listu (queue) procesa
}

RoundRobinScheduler::~RoundRobinScheduler() {

    delete processes;

}

void RoundRobinScheduler::add_process(const std::string &id, const int burst_time) const {

    processes->enqueue(Process(id, burst_time, burst_time));
}

void RoundRobinScheduler::set_quantum(const int _quantum) {
//_quantum je ulazni parametar funkcije, a quantum je vrijednost koja se čuva u klasi
    quantum=_quantum;
}

int RoundRobinScheduler::get_total_time() const {

    return total_time;
}

void RoundRobinScheduler::run() {  // Pokreće Round Robin simulaciju
    while (!processes->is_empty()) {   // Radi dok god lista procesa nije prazna
        Process p = processes->dequeue();    // Uzima prvi proces iz liste
        int executed = std::min(quantum, p.remaining_time); // Izvršava ili quantum ili koliko je ostalo
        p.remaining_time -= executed;  // Smanjuje preostalo vrijeme procesa
        total_time += executed;   // Sabira ukupno izvršeno vrijeme
        std::cout << "Process " << p.id << " executed for " << executed
                  << " units. Remaining: " << p.remaining_time << std::endl; // Ispis stanja procesa
        if (p.remaining_time > 0) {   // Ako proces nije završen
            processes->enqueue(p);    // Vraća ga na kraj liste
        }
    }
    std::cout << "All processes completed. Total time: " << total_time << std::endl; // Ispis kad svi završe
}

