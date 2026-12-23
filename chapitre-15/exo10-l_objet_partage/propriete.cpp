#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrivee, id;
    std::string action;
};

int main() {
    int nombre;
    if (!(std::cin >> nombre)) {
        return 0;
    }

    std::vector<Message> messages(nombre);
    for (auto& message : messages) {
        long long envoi, latence;
        std::cin >> envoi >> message.id >> message.action >> latence;
        message.arrivee = envoi + latence;
    }
    std::stable_sort(messages.begin(), messages.end(), [](const Message& a, const Message& b) {
        return a.arrivee < b.arrivee;
    });

    long long proprietaire = 0;
    int accordes = 0, refuses = 0, ignores = 0;
    for (const auto& message : messages) {
        const char* resultat;
        if (message.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = message.id;
                ++accordes;
                resultat = "ACCORDE";
            } else {
                ++refuses;
                resultat = "REFUSE";
            }
        } else if (message.id == proprietaire) {
            proprietaire = 0;
            resultat = "RENDU";
        } else {
            ++ignores;
            resultat = "IGNORE";
        }
        std::cout << message.arrivee << ' ' << message.id << ' ' << message.action << ' '
                  << resultat << '\n';
    }
    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores
              << "\nPROPRIETAIRE " << proprietaire << '\n';
}
