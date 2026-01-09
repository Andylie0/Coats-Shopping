#include "HTMLUserRepository.h"
#include <fstream>

HTMLUserRepository::HTMLUserRepository(const std::string &filename) : userRepository(filename) {}

void HTMLUserRepository::saveToFile() {
    std::ofstream fout(filename);
    fout << "<html><body><table border=\"1\">\n";
    fout << "<tr><td>Size</td><td>Price</td><td>Quantity</td><td>Color</td><td>Photograph</td></tr>\n";
    for (const auto& coat : coats) {
        fout << "<tr>"
             << "<td>" << coat.getSize1() << "</td>"
             << "<td>" << coat.getPrice() << "</td>"
             << "<td>" << coat.getQuantity() << "</td>"
             << "<td>" << coat.getColour() << "</td>"
             << "<td><a href=\"" << coat.getPhotographing() << "\">Link</a></td>"
             << "</tr>\n";
    }
    fout << "</table></body></html>\n";
    fout.close();
}
