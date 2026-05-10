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