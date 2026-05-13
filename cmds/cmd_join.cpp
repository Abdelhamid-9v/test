#include "../Core.hpp"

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
    }
    else
    {
        channel = it->second;


        if (channel->is_invite_only() && !channel->is_invited(client))
        {
            client->reply("473 " + client->get_nickname() + " " + chan_name + " :Cannot join channel (+i)\r\n");
            return;
        }

        // check +k
        if (!channel->get_password().empty())
        {
            std::string provided_pass = "";
            if (msg.args.size() > 1)
                provided_pass = msg.args[1];
        
            if (provided_pass != channel->get_password())
            {
                client->reply("475 " + client->get_nickname() + " " + chan_name + " :Cannot join channel (+k)\r\n");
                return;
            }
        }

        // Check Limit (+l)
        if (channel->get_limit() != -1 && (int)channel->get_members().size() >= channel->get_limit())
        {
            client->reply("471 " + client->get_nickname() + " " + chan_name + " :Cannot join channel (+l)\r\n");
            return;
        }
    }

    channel->add_client(client);

  
    std::string join_msg = ":" + client->get_nickname() + " JOIN :" + chan_name + "\r\n";
    channel->broadcast(join_msg, NULL);

}
