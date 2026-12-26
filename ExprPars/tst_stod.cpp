#include <iostream>
#include <string>

int main() {
    std::string s = "3.14159abc";
    std::size_t pos = 0;
    
    double val = std::stod(s, &pos);
    
    std::cout << "Value: " << val << '\n';      // Output: 3.14159
    std::cout << "Stopped at index: " << pos    // Output: 7 ('a')
              << std::endl;
    return 0;
}
