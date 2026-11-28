#pragma once

#include <string>

namespace calculator
{

struct Task{
    int firstValue{0};
    int secondValue{0};
    char operation{'\0'};
    int result{0};
    int complete_status{0};
};

class ILogger
{
    public:
    virtual ~ILogger() = default;

    virtual void info(const std::string& message) = 0;
    virtual void error(const std::string& message) = 0;
    virtual void warn(const std::string& message) = 0;
    virtual void debug(const std::string& meassage) = 0; 
};

class Logger: public ILogger
{
    public:
    static ILogger& getInstance();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void info(const std::string& message) override;
    void error(const std::string& message) override;
    void warn(const std::string& message) override;
    void debug(const std::string& message) override;

    private:
    Logger() = default;
};

class Application
{
    public:
        int run(int argc, char** argv);

    private:
        bool getTask(int argc, char** argv, ILogger& logger);
        void makeCalculate();
        void printResult() const;
        void printHelp() const;

        Task task_;
};

}