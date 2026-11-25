// // include necessary headers
// #include <cmath>
// #include <iostream>
//
// // function to calculate the area of a circle
// double calculateCircleArea(double radius) { return M_PI * radius * radius; }
//
// // function to validate an email address using regex
// bool validateEmailAddress(const std::string &email) {
//   // Placeholder for regex validation logic
//   return !email.empty() && email.find('@') != std::string::npos;
// }
//
// // main function
// int main() {
//   double radius;
//   std::cout << "Enter the radius of the circle: ";
//   std::cin >> radius;
//
//   double area = calculateCircleArea(radius);
//   std::cout << "The area of the circle is: " << area << std::endl;
//
//   std::cout << "Enter an email address: ";
//   std::string email;
//   std::cin >> email;
//
//   if (validateEmailAddress(email)) {
//     std::cout << "The email address is valid." << std::endl;
//   } else {
//     std::cout << "The email address is invalid." << std::endl;
//   }
//
//   return 0;
// }