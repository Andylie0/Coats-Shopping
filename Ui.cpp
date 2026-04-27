#include "Ui.h"

#include <algorithm>
#include <iostream>
#include <vector>
#include "Service.h"
#include "Exceptions.h"

Coats read() {
    std::string s,p,q;
    int size=0, price=0, quantity=0;
    while (true) {
        std::cout<<"Read the size of the coat: ";
        std::cin>>s;
        try {
            for (int i = 0; i < s.length(); i++) {
                if (!isdigit(s[i])) {
                    throw InputError("Invalid input\n");
                }
            }
            size = std::stoi(s);
            break;
        }catch (InputError &iie) {
            std::cout<<iie.what();
        }
    }
    if (size<0)
        size=-size;
    while (true) {
        std::cout<<"Read the price of the coat: ";
        std::cin>>p;
        try {
            for (int i = 0; i < p.length(); i++) {
                if (!isdigit(p[i])) {
                    throw InputError("Invalid input\n");
                }
            }
            price = std::stoi(p);
            break;
        }catch (InputError &iie) {
            std::cout<<iie.what();
        }
    }
    if (price<0)
        price=-price;
    while (true) {
        std::cout<<"Read the quantity of the coat: ";
        std::cin>>q;
        try {
            for (int i = 0; i < q.length(); i++) {
                if (!isdigit(q[i])) {
                    throw InputError("Invalid input\n");
                }
            }
            quantity = std::stoi(q);
            break;
        }catch (InputError &iie) {
            std::cout<<iie.what();
        }
    }
    if (quantity<0)
        quantity=-quantity;
    std::string col,photo;
    std::cout<<"Read the colour of the coat: ";
    std::cin>>col;
    std::cout<<"Read the photograph link of the coat: ";
    std::cin>>photo;
    Coats x(size,price,quantity,col,photo);
    return x;
}

void Ui::printMenuAdmin() {
    std::cout<<"1. Add a trenchcoat.\n";
    std::cout<<"2. Remove a trenchcoat.\n";
    std::cout<<"3. Update a trenchcoat.\n";
    std::cout<<"4. Print the array.\n";
    std::cout<<"5. Exit\n";
}

void Ui::printMenuUser() {
    std::cout<<"1. Add a trenchcoat.\n";
    std::cout<<"2. Print all the trenchcoats ordered.\n";
    std::cout<<"3. Remove one trenchcoat\n";
    std::cout<<"4. Exit\n";
}


void Ui::choice() {

    while(true){
        std::cout<<"1. User mode\n";
        std::cout<<"2. Admin mode\n";
        std::cout<<"3. Exit\n";
        std::string choice;
        std::cin>>choice;
        if (choice == "1") {
            userRun();
            return;
        }
        if (choice == "2") {
            run();
            return;
        }
        if (choice == "3") {
            return;
        }
        std::cout<<"Wrong choice.\n";
    }
}



void Ui::run() {
    std::cout<<"You have entered Admin mode!\n";
    while (true) {
        printMenuAdmin();
        int choice=0;
        std::cin>>choice;
        if (choice == 1) {
            Coats x = read();
            if (service.findElement(x))
                std::cout<<"Element already here, try again!\n";
            else
                service.addService(x), std::cout<<"Coat added successfully!\n";
        }
        else if (choice == 2) {
            Coats x = read();
            if (!this->service.findElement(x))
                std::cout<<"Element not present, try again!\n";
            else
                this->service.removeService(x), std::cout<<"Coat removed successfully!\n";
        }
        else if (choice == 3) {
            std::cout<<"Which coat do you want to change?\n";
            Coats x = read();
            if (!this->service.findElement(x))
                std::cout<<"Element not present, try again!\n";
            else {
                std::cout<<"Insert what you want to change!\n";
                Coats y = read();
                this->service.updateService(x,y);
                std::cout<<"Coat updated successfully!\n";
            }
        }
        else if (choice == 4) {
            for (int i=0;i<this->service.getSize();i++) {
                Coats x(this->service.getElement(i));
                std::cout<<"Coat "<<i+1<<"\n Size: "<<x.getSize1()<<"\n Price: "<<x.getPrice()<<"\n Quantity: "<<x.getQuantity()<<"\n Colour: "<<x.getColour()<<"\n Photo: "<<x.getPhotographing()<<"\n";
            }

        }
        else if (choice == 5) {
            std::cout<<"Thank you for using the program!";
            return;
        }
        else
            std::cout<<"Wrong choice!\n";
    }
}


void Ui::userRun() {
    std::vector<Coats>copy_service = this->service.getCoats();
    std::cout<<"You have entered User mode!\n";
    for (int i=0;i<this->service.getSizeUser();i++) {
        Coats x(this->service.getElementUser(i));
        auto it =std::find(copy_service.begin(),copy_service.end(),x);
        copy_service.erase(it);
    }
    while (true) {
        printMenuUser();
        std::string choice;
        std::cin>>choice;
        if (choice == "1") {
            int i=0;
            while (true){
                Coats x(copy_service.at(i));
                std::cout<<"Coat "<<i+1<<"\n Size: "<<x.getSize1()<<"\n Price: "<<x.getPrice()<<"\n Quantity: "<<x.getQuantity()<<"\n Colour: "<<x.getColour()<<"\n Photo: "<<x.getPhotographing()<<"\n";
                std::string input;
                std::cout<<"Do you want to add this coat? (y/n/e)\n";
                std::cin>>input;
                if (input == "y") {
                    this->service.addUser(copy_service.at(i));
                    auto it =std::find(copy_service.begin(),copy_service.end(),x);
                    copy_service.erase(it);
                    i++;
                    if (i == copy_service.size())
                        i=0;
                }
                else if (input == "e") {
                    break;
                }
                else if (input == "n") {
                    i++;
                    if (i == copy_service.size())
                        i=0;
                }
                else {
                    std::cout<<"Wrong input, try again!\n";
                }
            }

        }
        else if (choice == "2") {
            if (this->service.getSizeUser()==0)
                std::cout<<"No coats ordered!\n";
            for (int i=0;i<this->service.getSizeUser();i++) {
                Coats x(this->service.getElementUser(i));
                std::cout<<"Coat "<<i+1<<"\n Size: "<<x.getSize1()<<"\n Price: "<<x.getPrice()<<"\n Quantity: "<<x.getQuantity()<<"\n Colour: "<<x.getColour()<<"\n Photo: "<<x.getPhotographing()<<"\n";
            }
        }
        else if (choice == "3") {
            if (this->service.getSizeUser()==0) {
                std::cout<<"No coats to remove!\n";
                continue;
            }
            std::cout<<"Which coat do you want to remove?\n";
            Coats x = read();
            if (this->service.findUser(x)==0)
                std::cout<<"Element not present, try again!\n";
            else {
                this->service.removeUser(x);
                copy_service.push_back(x);
                std::cout<<"Coat deleted successfully!\n";
            }
        }
        else if (choice == "4") {
            std::cout<<"Thank you for using the program!";
            return;
        }
        else
            std::cout<<"Wrong input, try again!\n";
    }
}
