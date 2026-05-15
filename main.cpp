// #include "Core.hpp"
#include <iostream>

// // Fonction sghira bach n-ssn3ou les messages (mssg) b zerba f l'test
// mssg create_msg(std::string arg1 = "", std::string arg2 = "", std::string arg3 = "", std::string arg4 = "") {
//     mssg m;
//     if (!arg1.empty()) m.args.push_back(arg1);
//     if (!arg2.empty()) m.args.push_back(arg2);
//     if (!arg3.empty()) m.args.push_back(arg3);
//     if (!arg4.empty()) m.args.push_back(arg4);
//     return m;
// }

int main()
{
    // std::cout << "\n========== BIDAYAT L'TEST ==========\n" << std::endl;
    // Core server;

    // // 1. N-creyiw 2 dyal l'Clients (N-ftardou df3na l'FDs 4 w 5)
    // server.on_client_connect(4);
    // server.on_client_connect(5);

    // Client* abdelhamid = server.get_client(4);
    // Client* omar = server.get_client(5);

    // // (N-ftardou 3ndk set_nickname f Client)
    // // abdelhamid->set_nickname("abdelhamid");
    // // omar->set_nickname("omar");

    // std::cout << "\n--- TEST 1: JOIN ---" << std::endl;
    // mssg join_msg = create_msg("#1337");
    // server.cmd_join(abdelhamid, join_msg); // Abdelhamid ghay-creyi l'channel w y-wli Admin

    // std::cout << "\n--- TEST 2: TOPIC (Bda m-qfel) ---" << std::endl;
    // mssg topic_msg = create_msg("#1337", "Project ft_irc");
    // server.cmd_topic(abdelhamid, topic_msg); // Ghay-bdel l'topic 7it howa Admin

    // std::cout << "\n--- TEST 3: MODE (+l 2 w +k pass) ---" << std::endl;
    // mssg mode_msg = create_msg("#1337", "+lk", "2", "secret");
    // server.cmd_mode(abdelhamid, mode_msg); // Limit = 2, Pass = "secret"

    // std::cout << "\n--- TEST 4: JOIN (Omar ghay-7awel y-dkhel bla pass) ---" << std::endl;
    // mssg join_fail = create_msg("#1337");
    // server.cmd_join(omar, join_fail); // Khass y-red lih Error 475 (+k)

    // std::cout << "\n--- TEST 5: JOIN (Omar ghay-dkhel b pass s7i7) ---" << std::endl;
    // mssg join_success = create_msg("#1337", "secret");
    // server.cmd_join(omar, join_success); // Khass y-dkhel naja7

    // std::cout << "\n--- TEST 6: KICK ---" << std::endl;
    // mssg kick_msg = create_msg("#1337", omar->get_nickname(), "Zrebti a sat!");
    // server.cmd_kick(abdelhamid, kick_msg); // Abdelhamid ghay-jri 3la Omar

    // std::cout << "\n========== NIHAYAT L'TEST ==========\n" << std::endl;
    
    // // N-7iydou l'clients (Disconnect)
    // server.on_client_disconnect(4);
    // server.on_client_disconnect(5);


    for (size_t i = 0; i < 5; i++)
    {
        std::cout << i << std::endl;
    }
    
    return 0;
}