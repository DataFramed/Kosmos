#include "utils/environment.hpp"
#include <iomanip>
#include <iostream>
#include <csignal>

#ifdef __unix__
#include <sys/ioctl.h>
#include <termios.h>
#include <fcntl.h>
#endif

#ifdef _WIN32
#include <Windows.h>
#endif

using namespace Environment;

Dimensions Environment::getTerminalSize()
{
    Dimensions window_size;

    // Unix Implementation
#ifdef __unix__
    winsize wsize;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &wsize);
    window_size.rows = wsize.ws_row;
    window_size.cols = wsize.ws_col;
#endif

    // Windows Implementation
#ifdef _WIN32
    PCONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

    window_size.rows = csbi.dwSize.Y;
    window_size.cols = csbi.dwSize.X;
#endif

    return window_size;
}

std::function<void(int)> TerminalCallbackHandler::callback_ = 0;
bool TerminalCallbackHandler::active_ = false;

TerminalCallbackHandler::TerminalCallbackHandler()
{
    // Associate terminal window callback with the wrapper
#ifdef __unix__
    signal(SIGWINCH, callback_wrapper);
    active_ = true;
#endif
}

TerminalCallbackHandler::~TerminalCallbackHandler()
{
    // End callback signaling
#ifdef __unix__
    signal(SIGWINCH, SIG_IGN);
#endif
}

void TerminalCallbackHandler::attach_callback(std::function<void(int)> callback)
{
    callback_ = callback;
}

void TerminalCallbackHandler::callback_wrapper(int foo)
{
    // Pause callback signalling, clear window
#ifdef __unix__
    signal(SIGWINCH, SIG_IGN);
    system("clear");
#endif

#ifdef _WIN32
    system("clr");
#endif

    // Call function (if defined)
    if (callback_) callback_(foo);

#ifdef __unix__
    signal(SIGWINCH, callback_wrapper);
#endif
}

#ifdef __unix__
#include <termios.h>
void Environment::echo(bool enable)
{
    termios attributes;
    tcgetattr(STDIN_FILENO, &attributes);
    
    // Check if terminal is already in the correct mode - exit if so
    if (enable == (attributes.c_lflag & ECHO)) return;

    // Flip the echo bit...
    attributes.c_lflag ^= ECHO;

    tcsetattr(STDIN_FILENO, TCSANOW, &attributes);
}

bool Environment::echo()
{
    termios attributes;
    tcgetattr(STDIN_FILENO, &attributes);
    return (attributes.c_lflag & ECHO) ? true : false;
}

void Environment::handling(InputHandling method)
{
    termios attributes;
    tcgetattr(STDIN_FILENO, &attributes);
    
    // Check if terminal is already in the correct mode - exit if so
    if ((method == InputHandling::ByLine) == (attributes.c_lflag & ICANON)) return;

    // Flip the ICANON bit...
    attributes.c_lflag ^= ICANON;

    tcsetattr(STDIN_FILENO, TCSANOW, &attributes);
}

InputHandling Environment::handling()
{
    termios attributes;
    tcgetattr(STDIN_FILENO, &attributes);
    return (attributes.c_lflag & ICANON) ? InputHandling::ByLine : InputHandling::ByKey;
}

int Environment::await_keypress()
{
    return getchar();
}

// Work-In-Progress
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}
#endif
