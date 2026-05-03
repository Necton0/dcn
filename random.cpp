#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(std::time(0)); // seed
    int randomNumber = std::rand() % 6; // range [1, 100]

    std::cout << "Random number: " << randomNumber << std::endl;

    return 0;
}
