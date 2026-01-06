//
// Created by aldin on 21/04/2025.
//
#include "../include/ProcessQueue.h"

#include <algorithm>
#include <stdexcept>

/**
 * These methods are already implemented for you; do not edit them.
 */
const Node* ProcessQueue::get_head() const {
    return head;
}

const Node* ProcessQueue::get_tail() const {
    return tail;
}

/**
 * Your implementations below this comment.
 */
void ProcessQueue::enqueue(const Process& process) { // Dodaje novi proces na kraj reda
    Node* new_node = new Node(process);              // Kreira novi node sa procesom
    if (head == nullptr) {                           // Ako je red prazan
        head = new_node;                             // Novi node postaje prvi
        tail = new_node;                             // I ujedno zadnji
        new_node->next = new_node;                   // I ide u krug, kruzna veza
    } else {                                         // Ako red već ima elemenata
        new_node->next = head;                       // Novi node pokazuje na prvi
        tail->next = new_node;                       // Stari zadnji pokazuje na novi
        tail = new_node;                             // Novi node postaje zadnji
    }
    ++length;                                        // Povećava broj elemenata u redu
}

Process ProcessQueue::dequeue() {                     // Uklanja i vraća proces sa početka reda
    if (head == nullptr) {                            // Provjerava da li je red prazan
        throw std::out_of_range("Queue is empty");    // Ako jeste, baca grešku
    }
    Node* temp = head;                                // Pamti trenutni prvi node
    Process process = temp->process;                  // Uzimam proces iz tog node-a
    if (head == tail) {                               // Ako postoji samo jedan element
        head = nullptr;                               // Red postaje prazan
        tail = nullptr;
    } else {                                          // Ako ima više elemenata
        head = head->next;                            // Pomjera head na sljedeći node
        tail->next = head;                            // Održava kružnu vezu
    }
    delete temp;                                      // Briše stari prvi node iz memorije
    --length;                                         // Smanjuje broj elemenata u redu
    return process;                                   // Vraća uklonjeni proces
}

Process& ProcessQueue::peek() const {//peek samo pogleda koji je prvi proces u redu, ali ga ne uklanja
    if (head == nullptr) {                          // Provjerava da li je red prazan
        throw std::out_of_range("Queue is empty");  // Ako jeste, baca grešku
    }
    return head->process;// Vraća prvi proces u redu
}


bool ProcessQueue::is_empty() const {

    return head == nullptr;
}

int ProcessQueue::size() const {

    return length;
}

ProcessQueue::~ProcessQueue() {          // Destruktor koji čisti cijeli red
    while (head != nullptr) {            // Dok god ima elemenata u redu
        dequeue();                       // Uklanja jedan po jedan node
    }
}

//Ovaj konstruktor omogućava da odmah napravimo red sa više procesa.”
ProcessQueue::ProcessQueue(std::initializer_list<Process> queue) {
    for (const auto& p : queue) {   // Prolazi kroz sve procese
        enqueue(p);   // Dodaje svaki proces u red
    }
}


ProcessQueue::ProcessQueue(const ProcessQueue &src) {   // Copy konstruktor – pravi kopiju postojećeg reda
    if (src.head == nullptr) return;  // Ako je izvorni red prazan, nema šta kopirati
    Node* current = src.head;     // Kreće od prvog elementa izvornog reda
    do {
        enqueue(current->process); // Dodaje kopiju procesa u novi red
        current = current->next;  // Prelazi na sljedeći node
    } while (current != src.head);  // Staje kad se vrati na početak (circular queue)
}

// Copy assignment – kopira drugi red u ovaj
ProcessQueue& ProcessQueue::operator=(const ProcessQueue &src) {
    if (this != &src) {  // Provjera da ne kopiramo sami sebe
        while (!is_empty()) dequeue();  // Briše postojeće elemente iz reda
        if (src.head != nullptr) {      // Ako izvorni red nije prazan
            Node* current = src.head;   // Kreće od prvog elementa izvora
            do {
                enqueue(current->process);   // Kopira proces u ovaj red
                current = current->next;   // Prelazi na sljedeći node
            } while (current != src.head);   // Staje kad se vrati na početak
        }
    }
    return *this;    // Vraća ovaj objekat
}

// Move konstruktor – preuzima podatke iz drugog reda
ProcessQueue::ProcessQueue(ProcessQueue &&src) noexcept {
    head = src.head;                                     // Preuzima pointer na prvi node
    tail = src.tail;                                     // Preuzima pointer na zadnji node
    length = src.length;                                 // Preuzima broj elemenata
    src.head = nullptr;                                  // Ostavlja izvorni red praznim
    src.tail = nullptr;                                  // Sprječava duplo brisanje memorije
    src.length = 0;                                      // Resetuje veličinu izvornog reda
}

// Move assignment – preuzima podatke iz druge liste, ako prva lista vec ima podatke
// onda ih brise
ProcessQueue& ProcessQueue::operator=(ProcessQueue &&src) noexcept {
    if (this != &src) {                                              // Provjera da ne preuzimamo sami sebe
        while (!is_empty()) dequeue();                               // Briše postojeće elemente iz reda
        head = src.head;                                             // Preuzima pointer na prvi node
        tail = src.tail;                                             // Preuzima pointer na zadnji node
        length = src.length;                                         // Preuzima broj elemenata
        src.head = nullptr;                                          // Postavlja izvorni red kao prazan
        src.tail = nullptr;                                          // Sprječava duplo brisanje memorije
        src.length = 0;                                              // Resetuje veličinu izvornog reda
    }
    return *this;                                                    // Vraća ovaj objekat
}


