#include <stdlib.h>

int trool() {
    // Si on est sous Windows
    #ifdef _WIN32
        system("start chrome https://www.youtube.com/watch?v=Aq5WXmQQooo");
    
    // Si on est sous Linux
    #elif __linux__
        system("google-chrome https://www.youtube.com/watch?v=Aq5WXmQQooo &");
        
    // Si on est sous Mac
    #elif __APPLE__
        system("open -a \"Google Chrome\" https://www.youtube.com/watch?v=Aq5WXmQQooo &");
    #endif
    return 0;
}

