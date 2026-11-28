#include "application.hpp"
#include <iostream>

int main(int argc, char** argv)
{
    try
    {
    calculator::Application app;
    app.run(argc, argv);
    } catch (const std::exception &e) 
    {
        calculator::Logger::getInstance().error(e.what());
        std::cerr << e.what() << '\n';
        return 1;
    } 
    return 0;
}
