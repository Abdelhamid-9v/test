#include <iostream>

#include "mssg.hpp"





mssg parse_msg(std::string line)
{
    mssg msg;

    if (!line.empty() && line[line.size() - 1] == '\n')
        line.erase(line.size() - 1);
    if (!line.empty() && line[line.size() - 1] == '\r')
        line.erase(line.size() - 1);
    
    size_t i = 0;
    while (i < line.size() && line[i] == ' ')
        i++;
    if(line[i] == ':')
    {
        size_t sp_index = line.find(' ', i);
        if (sp_index != std::string::npos)
        {
            msg.sender = line.substr(i + 1, sp_index - i - 1);
            i = sp_index;
        }
    }

    while (i < line.size() && line[i] == ' ')
        i++;
    size_t sp_index = line.find(' ', i);
    if (sp_index != std::string::npos) {
        msg.cmd = line.substr(i, sp_index - i);
        i = sp_index;
    } else {
        msg.cmd = line.substr(i);
        return msg;
    }


    while (i < line.size())
    {
        while (i < line.size() && line[i] == ' ')
            i++;
        if (i >= line.size())
            break;
        if (line[i] == ':')
        {
            msg.args.push_back(line.substr(i+1));
            break;
        }
        else{
            size_t sp_index = line.find(' ', i);
            if (sp_index != std::string::npos)
            {
                msg.args.push_back(line.substr(i, sp_index - i));
                i = sp_index;
            }
            else
            {
                msg.args.push_back(line.substr(i));
                break;
            }
        }
    }
    return msg;
}



void print_msg(const mssg& msg) {
    std::cout << "Sender : [" << msg.sender << "]\n";
    std::cout << "Command: [" << msg.cmd << "]\n";
    for (size_t i = 0; i < msg.args.size(); i++) {
        std::cout << "Arg " << i << "  : [" << msg.args[i] << "]\n";
    }
    std::cout << "----------------------\n";
}

int main(){
    std::cout <<"----------------------\n";

    std::cout << "TEST 1: Simple Command\n";
    mssg test1 = parse_msg("JOIN #1337\r\n");
    print_msg(test1);

    std::cout << "TEST 2: The Colon Rule\n";
    mssg test2 = parse_msg("PRIVMSG #1337 :Salam drari cv!\r\n");
    print_msg(test2);
    
    std::cout << "TEST 3: Full Anatomy\n";
    mssg test3 = parse_msg(":abdelhamid KICK #1337 Omar :Fik sda3\r\n");
    print_msg(test3);

    return 0;
}