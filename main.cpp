#include "Core.hpp"
#include <iostream>

int main() {
    Core engine;

    std::cout << "\n=== 1. NAS KAY-DKHLOU L'SERVER ===" << std::endl;
    engine.on_client_connect(4); // FD 4 (matalan Ali)
    engine.on_client_connect(5); // FD 5 (matalan Omar)

    std::cout << "\n=== 2. NAS KAY-JOINIW L'CHANNEL #1337 ===" << std::endl;
    engine.process_input(4, "JOIN #1337\r\n");
    engine.process_input(5, "JOIN #1337\r\n");

    std::cout << "\n=== 3. ALI (FD 4) KAY-SIFT MESSAGE L'CHANNEL ===" << std::endl;
    engine.process_input(4, "PRIVMSG #1337 :Salam alaykom a drari!\r\n");

    std::cout << "\n=== 4. OMAR (FD 5) KAY-JAWB ===" << std::endl;
    engine.process_input(5, "PRIVMSG #1337 :Wa alaykom salam a sat!\r\n");

    std::cout << "\n=== 5. ERROR TEST (Command ma m3rofach) ===" << std::endl;
    engine.process_input(4, "HACK #1337 :Bghit n-pirati\r\n");

    std::cout << "\n=== 6. NAS KAY-KHERJOU ===" << std::endl;
    engine.on_client_disconnect(4);
    engine.on_client_disconnect(5);

    return 0;
}