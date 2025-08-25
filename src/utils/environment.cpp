#include "utils/environment.hpp"
#include <iomanip>
#include <iostream>
#include <csignal>

#ifdef __unix__
#include <sys/ioctl.h>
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

TerminalCallbackHandler::TerminalCallbackHandler()
{
    // Associate terminal window callback with the wrapper
#ifdef __unix__
    signal(SIGWINCH, callback_wrapper);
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