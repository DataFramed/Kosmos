#pragma once
#include <functional>

/*--------------------------------------------------
This header file provides an abstracted interface
to the underlying OS & Environment.  
--------------------------------------------------*/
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

        // Check if the handler is connected
        bool is_active() { return callback_ && active_; }

        // Delete copy c'tors - Singleton
        TerminalCallbackHandler(TerminalCallbackHandler const&) = delete;
        void operator=(TerminalCallbackHandler const&)          = delete;

    private:
        TerminalCallbackHandler();
        static std::function<void(int)> callback_;
        static void callback_wrapper(int foo);
        static bool active_;
    };

    void echo(bool enable);
    bool echo();

    enum struct InputHandling 
    {
        ByLine,
        ByKey
    };

    void handling(InputHandling method);
    InputHandling handling();

    int await_keypress();
}
