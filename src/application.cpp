#include <iostream>
#include <string>
#include <nlohmann/json.hpp>
#include "application.hpp"
#include "math_lib.h"

using json = nlohmann::json; 

namespace calculator
{

        int Application::run(int argc, char** argv)
        {
            ILogger& logger = Logger::getInstance();
            logger.info("Application started");

            if (!getTask(argc, argv, logger))
            {
                logger.info("Help message displayed");
                return 0;
            }

            makeCalculate();
            printResult();
            logger.info("Calculation successful");
            return 0; 
        }

        bool Application::getTask(int argc, char** argv, ILogger& logger)
        {
            if (argc < 2)
            {
                throw std::invalid_argument("Error: no input data\n");
            }

            std::string json_string = argv[1];

            if (json_string == "--help")
            {
                printHelp();
                return false;
            }

            logger.debug("Parsing json: " + json_string);

            json data = json::parse(json_string);

            if (!data.contains("firstValue") || !data.contains("operation")) 
            {
            throw std::invalid_argument("Error: missing required fields (firstValue or operation)\n");
            }

            task_.firstValue = data["firstValue"].get<int>();
            task_.secondValue = data.value("secondValue", 0);
            task_.operation = data["operation"].get<std::string>().at(0);
            return true;
        }

        void Application::makeCalculate()
        {
          int error_code = 0;

            switch (task_.operation)
            {
            case '+':
            error_code = calcs::addition(task_.firstValue, task_.secondValue, &task_.result);
            break;

            case '-':
            error_code = calcs::subtraction(task_.firstValue, task_.secondValue, &task_.result);
            break;

            case '*':
            error_code = calcs::multiplication(task_.firstValue, task_.secondValue, &task_.result);
            break;

            case '/':
            error_code = calcs::division(task_.firstValue, task_.secondValue, &task_.result);
            break;

            case '^':
            error_code = calcs::power(task_.firstValue, task_.secondValue, &task_.result);
            break;

            case '!':
            error_code = calcs::factorial(task_.firstValue, &task_.result);
            break;

            default:
            error_code = -1;
            break;
            }

            task_.complete_status = error_code;
            if (error_code != calcs::ok)
            {
                switch (error_code)
                {
                    case calcs::error_negative_power:
                    throw std::invalid_argument("Error: can not raise integer to a negative power\n");

                    case calcs::error_negative_factorial:
                    throw std::invalid_argument("Error: factorial of negative number is not defined\n");

                    case calcs::error_null_division:
                    throw std::domain_error("Error: can not divide by 0\n");

                    case calcs::error_overflow:
                    throw std::overflow_error("Error: variable overflow\n");

                    default:
                    throw std::runtime_error("Unknown error\n");
                }
            }  
        }

        void Application::printResult() const
        {
            std::cout << "Result: " << task_.result << '\n';
        }

        void Application::printHelp() const
        {
            std::cout << "help:" << '\n';
            std::cout << "usage: calculator '{\"firstValue\": integer, \"secondValue\": integer, \"operation\": \"operation\"}'\n" << '\n';
            std::cout << "available operations: +, -, *, /, ^, !\n";
            std::cout << "use --help to see this message" << '\n';
        }

} // namespace calculator