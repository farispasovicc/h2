//
// Created by aldin on 21/04/2025.
//

#ifndef PROCESSQUEUE_H
#define PROCESSQUEUE_H
#include "Node.h"
#include "Process.h"
// ProcessQueue predstavlja red procesa za Round Robin algoritam
class ProcessQueue {
private:
    Node* head{};        // Prvi element u redu
    Node* tail{};        // Zadnji element u redu
    int length{0};       // Broj procesa u redu
public:
    // constructors
    ProcessQueue() = default; // Pravi prazan red
    ProcessQueue(std::initializer_list<Process> queue); // Kreira red s početnim procesima
    // copy semantics
    ProcessQueue(const ProcessQueue& src);              // Kopira postojeći red
    ProcessQueue& operator=(const ProcessQueue& src);   // Dodjeljuje kopiju reda
    // move semantics
    ProcessQueue(ProcessQueue&& src) noexcept;           // Preuzima podatke bez kopiranja
    ProcessQueue& operator=(ProcessQueue&& src) noexcept;// Move dodjela
    // destructor
    ~ProcessQueue();

    void enqueue(const Process& process);                // Dodaje proces na kraj reda
    Process dequeue();                                   // Uklanja proces s početka reda
    bool is_empty() const;                                // Provjerava da li je red prazan
    int size() const;                                    // Vraća broj procesa
    Process& peek() const;                               // Vraća prvi proces bez uklanjanja

    // Already implemented, do not remove or edit
    const Node* get_head() const;
    const Node* get_tail() const;
};

#endif //PROCESSQUEUE_H
