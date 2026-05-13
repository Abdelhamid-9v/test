#include "../Core.hpp"


void Core::cmd_part(Client* client, mssg& msg)
{
    if (msg.args.size() < 1)
    {
        client->reply("461 " + client->get_nickname() + " PART :Not enough parameters\r\n");
        return ;
    }
    
    std::string target = msg.args[0];
    std::string reason = "Leaving";
    
    if (msg.args.size() > 1)
    {
        reason = msg.args[1];
    }

    std::map<std::string, Channel*>::iterator it = channels.find(target);
    
    if (it != channels.end())
    {
        if(it->second->is_member(client))
        {
            std::string part_msg = ":" + client->get_nickname() + " PART " + target + " :" + reason + "\r\n";
            it->second->broadcast(part_msg, client);
            client->reply(part_msg);
            it->second->remove_client(client);
            if(it->second->is_operator(client))
                it->second->remove_operator(client);
        }
        else
        {
            client->reply("442 " + client->get_nickname() + " " + target + " :You're not on that channel\r\n");
        }
    } else
    {
        client->reply("403 " + client->get_nickname() + " " + target + " :No such channel\r\n");
    }
}