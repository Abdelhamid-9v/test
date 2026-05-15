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

Client* Core::get_client(int fd) 
{
    return clients[fd];
}

void Core::on_client_connect(int fd) {
    Client* new_client = new Client(fd);
    clients[fd] = new_client;
    std::cout << "[Core] Client connected on FD: " << fd << std::endl;
}

void Core::on_client_disconnect(int fd)
{
    std::map<int, Client*>::iterator it = clients.find(fd);
    
    if (it != clients.end()) {
        Client* client_to_remove = it->second;

        std::map<std::string, Channel*>::iterator chan_it = channels.begin();
        while (chan_it != channels.end())
        {
            chan_it->second->remove_client(client_to_remove);
            if (chan_it->second->is_operator(client_to_remove))
                chan_it->second->remove_operator(client_to_remove);

            if (chan_it->second->get_members().empty())
            {
                delete chan_it->second;
                channels.erase(chan_it++);
            }
            else
                ++chan_it;
        }

        delete client_to_remove;
        clients.erase(it);
        
        std::cout << "[Core] Client disconnected on FD: " << fd << std::endl;
    }
}

std::vector<std::string> Core::split(const std::string& s, char delimiter)
{
    std::vector<std::string> tokens;
    std::string token = "";
    for (size_t i = 0; i < s.length(); ++i)
    {
        if (s[i] == delimiter)
        {
            if (!token.empty())
                tokens.push_back(token);
            token.clear();
        }
        else
        {
            token += s[i];
        }
    }
    if (!token.empty())
        tokens.push_back(token);
    return tokens;
}