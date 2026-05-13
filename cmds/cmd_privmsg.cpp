#include "../Core.hpp"

void Core::cmd_privmsg(Client* client, mssg& msg)
{

    if (msg.args.size() < 2)
    {
        client->reply("412 " + client->get_nickname() + " :No text to send\r\n");
        return;
    }

    std::string target = msg.args[0];
    std::string text = msg.args[1];

    std::map<std::string, Channel*>::iterator it = channels.find(target);
    
    if (it != channels.end())
    {
        std::string full_msg = ":" + client->get_nickname() + " PRIVMSG " + target + " :" + text + "\r\n";
        it->second->broadcast(full_msg, client);
    } else
    {
        client->reply("401 " + client->get_nickname() + " " + target + " :No such nick/channel\r\n");
    }
}