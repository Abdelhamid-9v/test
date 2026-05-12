#include "Core.hpp"
#include <iostream>

Core::Core() {}

Core::Core(const Core& src)
{
    *this = src;
}

Core& Core::operator=(const Core& rhs)
{
    if (this != &rhs) {
        this->clients = rhs.clients;
        this->channels = rhs.channels;
    }
    return *this;
}

Core::~Core() {
    for (std::map<int, Client*>::iterator it = clients.begin(); it != clients.end(); ++it) {
        delete it->second;
    }
    clients.clear();

    for (std::map<std::string, Channel*>::iterator it = channels.begin(); it != channels.end(); ++it) {
        delete it->second;
    }
    channels.clear();
}


void Core::on_client_connect(int fd) {
    Client* new_client = new Client(fd);
    clients[fd] = new_client;
    std::cout << "[Core] Client connected on FD: " << fd << std::endl;
}

void Core::on_client_disconnect(int fd) {
    std::map<int, Client*>::iterator it = clients.find(fd);
    
    if (it != clients.end()) {
        Client* client_to_remove = it->second;

        std::map<std::string, Channel*>::iterator chan_it;
        for (chan_it = channels.begin(); chan_it != channels.end(); ++chan_it)
        {
            chan_it->second->remove_client(client_to_remove);
        }

        delete client_to_remove;
        clients.erase(it);
        
        std::cout << "[Core] Client disconnected on FD: " << fd << std::endl;
    }
}



void Core::cmd_join(Client* client, mssg& msg) {
    if (msg.args.empty())
    {
        client->reply("461 " + client->get_nickname() + " JOIN :Not enough parameters\r\n");
        return;
    }

    std::string chan_name = msg.args[0];
    
    std::map<std::string, Channel*>::iterator it = channels.find(chan_name);
    Channel* channel;

    if (it == channels.end())
    {
        channel = new Channel(chan_name);
        channels[chan_name] = channel;
        channel->add_operator(client);
    } else
        channel = it->second;

    channel->add_client(client);

  
    std::string join_msg = ":" + client->get_nickname() + " JOIN :" + chan_name + "\r\n";
    channel->broadcast(join_msg, NULL);

}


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
void Core::cmd_kick(Client* client, mssg& msg)
{
    if (msg.args.size() < 2)
    {
       client->reply("461 " + client->get_nickname() + " KICK :Not enough parameters\r\n");
       return ;
    }

    std::string target_channel = msg.args[0];
    std::string target_nickname = msg.args[1];
    std::string reason = "kicked by admin :)";
    if (msg.args.size() > 2)
        reason = msg.args[2];
    
    std::map<std::string, Channel*>::iterator it = channels.find(target_channel);

     if (it != channels.end())
    {
        if(it->second->is_member(client))
        {
            if(it->second->is_operator(client))
            {
                Client* target_client = NULL;
                std::map<int, Client*>::iterator it_c;
                for (it_c = clients.begin(); it_c != clients.end(); ++it_c)
                {
                    if (it_c->second->get_nickname() == target_nickname)
                    {
                        target_client = it_c->second;
                        break;
                    }
                }

                if (target_client == NULL)
                {
                    client->reply("401 " + client->get_nickname() + " " + target_nickname + " :No such nick/channel\r\n");
                    return ;
                }

                if (it->second->is_member(target_client))
                {
                    std::string kick_msg = ":" + client->get_nickname() + " KICK " + target_channel + " " + target_nickname + " :" + reason + "\r\n";

                    it->second->broadcast(kick_msg, NULL);

                    it->second->remove_client(target_client);
                    if (it->second->is_operator(target_client))
                        it->second->remove_operator(target_client);
                }
                else
                {
                    client->reply("441 " + client->get_nickname() + " " + target_nickname + " " + target_channel + " :They aren't on that channel\r\n");
                }
            }
            else
            {
                client->reply("482 " + client->get_nickname() + " " + target_channel + " :You're not channel operator\r\n");
            }
        }
        else
        {
            client->reply("442 " + client->get_nickname() + " " + target_channel + " :You're not on that channel\r\n");
        }
    } else
    {
        client->reply("403 " + client->get_nickname() + " " + target_channel + " :No such channel\r\n");
    }
}