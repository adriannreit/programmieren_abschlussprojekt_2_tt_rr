#include <iostream>
#include <Eigen/Dense>

int main() {
    Eigen::Matrix2d K;
    K <<  1.0, -1.0,
         -1.0,  1.0;

    Eigen::Vector2d u(0.0, 0.5);
    Eigen::Vector2d F = K * u;

    std::cout << "Eigen funktioniert! F =\n" << F << std::endl;
    return 0;
}