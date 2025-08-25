#pragma once
#include <functional>

namespace Environment
{
    struct Dimensions
    {
        short rows;
        short cols;
    };

    Dimensions getTerminalSize();

    typedef void (*Callback) (int);

    // Singleton that handles callbacks from the terminal window
    class TerminalCallbackHandler
    {
    public:
    ~TerminalCallbackHandler() noexcept;
        static TerminalCallbackHandler& getInstance()
        {
            static TerminalCallbackHandler instance;
            return instance;
        }

        // Function to be called when terminal updates
        void attach_callback(std::function<void(int)> callback);

        // Delete copy c'tors - Singleton
        TerminalCallbackHandler(TerminalCallbackHandler const&) = delete;
        void operator=(TerminalCallbackHandler const&)          = delete;

    private:
        TerminalCallbackHandler();
        static std::function<void(int)> callback_;
        static void callback_wrapper(int foo);
    };
}
