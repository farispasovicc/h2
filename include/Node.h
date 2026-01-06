//
// Created by aldin on 21/04/2025.
//

#ifndef NODE_H
#define NODE_H
#include <utility> // koristi se zbog std::move

#include "Process.h"

struct Node { // jedan clan linked liste
    // Ovdje čuvamo jedan proces koji trenutno stoji u redu i čeka da dođe na izvršavanje.”
    Process process{};
    Node* next{}; // Pointer na sljedeci node u listi

    Node() = default; // default konstruktor za kreiranje praznog noda
    // Konstruktor koji prima proces i izbjegava nepotrebno kopiranje
    explicit Node(Process process): process(std::move(process)) {}
    Node(Process process, Node* next) : process(std::move(process)), next(next) {}
    // Konstruktor koji odmah povezuje node sa sljedećim u listi
};

#endif //NODE_H
