#include <QApplication>
#include <iostream>
#include "GUI.h"

void autoCompleteCoats() {
    std::ifstream fin("../copy.txt");
    std::ofstream fout("../coats.txt");
    Coats s;
    while (fin>>s)
        fout<< s.getSize1() << "," << s.getPrice() << "," << s.getQuantity() << "," <<
            s.getColour() << "," << s.getPhotographing() << "\n";
    fin.close();
    fout.close();
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    autoCompleteCoats();
    std::string c;
    std::string user, repo;
    int choice;
    std::cout << "Choose file type for saving trench coats list:\n";
    std::cout << "1. CSV\n";
    std::cout << "2. HTML\n";
    std::cin >> choice;
    if (choice == 1) {
        c="csv";
        repo = "../coats.txt";
        user = "../user.csv";
    }else if (choice == 2) {
        c="html";
        repo = "../coats.txt";
        user = "../user.csv";
    }
    else {
        std::cout << "Invalid choice!\n";
        return 1;
    }

    GUI gui(repo, user, c);
    gui.show();

    return app.exec();
}
