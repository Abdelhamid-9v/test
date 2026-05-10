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
void Core::process_input(int fd, std::string raw_text)
{

    std::map<int, Client*>::iterator it = clients.find(fd);
    if (it == clients.end())
        return;


    Client* client = it->second;

    mssg parsed = parse_msg(raw_text);


    if (parsed.cmd == "JOIN")
        cmd_join(client, parsed);
    else if (parsed.cmd == "PRIVMSG")
        cmd_privmsg(client, parsed);
    else if (!parsed.cmd.empty())
        client->reply("421 " + client->get_nickname() + " " + parsed.cmd + " :Unknown command\r\n");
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

mssg Core::parse_msg(std::string line) {
    mssg msg;

    if (!line.empty() && line[line.size() - 1] == '\n')
        line.erase(line.size() - 1);
    if (!line.empty() && line[line.size() - 1] == '\r')
        line.erase(line.size() - 1);
    
    size_t i = 0;
    while (i < line.size() && line[i] == ' ') i++;

    if(i < line.size() && line[i] == ':') {
        size_t sp_index = line.find(' ', i);
        if (sp_index != std::string::npos) {
            msg.sender = line.substr(i + 1, sp_index - i - 1);
            i = sp_index;
        }
    }

    while (i < line.size() && line[i] == ' ') i++;

    size_t sp_index = line.find(' ', i);
    if (sp_index != std::string::npos) {
        msg.cmd = line.substr(i, sp_index - i);
        i = sp_index;
    } else {
        if (i < line.size()) msg.cmd = line.substr(i);
        return msg;
    }

    while (i < line.size()) {
        while (i < line.size() && line[i] == ' ') i++;
        if (i >= line.size()) break;
            
        if (line[i] == ':') {
            msg.args.push_back(line.substr(i+1));
            break;
        } else {
            size_t sp_index = line.find(' ', i);
            if (sp_index != std::string::npos) {
                msg.args.push_back(line.substr(i, sp_index - i));
                i = sp_index;
            } else {
                msg.args.push_back(line.substr(i));
                break;
            }
        }
    }
    return msg;
}