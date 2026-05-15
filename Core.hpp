#ifndef CORE_HPP
#define CORE_HPP

#include <map>
#include <string>
#include <cstdlib>
#include "Client.hpp"
#include "Channel.hpp"
#include "mssg.hpp"

class Core {
private:
    std::map<int, Client*>          clients;
    std::map<std::string, Channel*> channels;


    std::vector<std::string>    split(const std::string& s, char delimiter);
    mssg                        parse_msg(std::string line);

public:
    Core();
    Core(const Core& src);
    Core& operator=(const Core& rhs);
    ~Core();

    void        on_client_connect(int fd);
    void        on_client_disconnect(int fd);
    void        process_input(int fd, std::string text);
    Client*     get_client(int fd);

    void        cmd_join(Client* client, mssg& msg);
    void        cmd_privmsg(Client* client, mssg& msg);

    void        cmd_part(Client* client, mssg& msg);
    void        cmd_kick(Client* client, mssg& msg);
    void        cmd_invite(Client* client, mssg& msg);
    void        cmd_topic(Client* client, mssg& msg);
    void        cmd_mode(Client* client, mssg& msg);

};

#endif