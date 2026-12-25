
#include <string>
#include <string_view>

#include "util.hpp"

using namespace std::literals;

[[nodiscard]]
std::string replace_ext(std::string_view fn, std::string_view ext)
{
	std::string ret;
	auto p = fn.find_last_of(".");
	if (p == std::string_view::npos)
	{
		ret += fn;
	} else {
		ret += fn.substr(0, p);
	}

	ret += ".";
	ret += ext;
	return ret;
}

bool strmat(const char* pat, const char* str)
{
	bool pae = (pat[0] == 0);
	bool sae = (str[0] == 0);

	char pc = pat[0];
	char sc = str[0];

	if (pae && sae) return true;

	if (sae) {
		if (pc != '*') return false;
		return strmat(pat+1, str);
	}

	if (pae)
		return false;

	switch (pc)
	{
	case '?':
		return strmat(pat+1, str+1);
	case '*':
		return strmat(pat, str+1) || strmat(pat+1, str);
	default:
		return (pc == sc) && strmat(pat+1, str+1);
	}
}

bool strmat(const std::string& pat, const std::string& str)
{
	return strmat(pat.c_str(), str.c_str());
}

[[nodiscard]]
std::string pritty(long long i, const char*)
{
	return std::to_string(i);
}

#include <iostream>

#include <termios.h>
#include <unistd.h>
#include <stdio.h>

void set_stdin_binary()
{
	std::cin.setf(std::ios_base::binary);
}

void set_stdout_binary()
{
	std::cout.setf(std::ios_base::binary);
}

std::string pwd;

#include <fcntl.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <termios.h>
#include <unistd.h>

class TerminalEchoGuard {
public:
    explicit TerminalEchoGuard(int fd) : fd_(fd) {
        if (tcgetattr(fd_, &orig_) != 0) {
            throw std::runtime_error("Failed to get terminal attributes");
        }
        termios no_echo = orig_;
        no_echo.c_lflag &= ~ECHO; // Disable echoing characters
        if (tcsetattr(fd_, TCSAFLUSH, &no_echo) != 0) {
            throw std::runtime_error("Failed to disable terminal echo");
        }
    }

    ~TerminalEchoGuard() {
        tcsetattr(fd_, TCSAFLUSH, &orig_); // Always restore echo
    }

    // Prevent copying
    TerminalEchoGuard(const TerminalEchoGuard&) = delete;
    TerminalEchoGuard& operator=(const TerminalEchoGuard&) = delete;

private:
    int fd_;
    termios orig_{};
};

void getpwd(const char* prompt, bool echo)
{
    // O_RDWR allows writing the prompt and reading the input from the same tty
    int tty_fd = open("/dev/tty", O_RDWR | O_NOCTTY);
    if (tty_fd == -1) {
        throw std::runtime_error("No controlling terminal available (/dev/tty)");
    }

    pwd.clear();
    try {
        TerminalEchoGuard guard(tty_fd);

        // Write prompt directly to the terminal (not stdout, which might also be piped)
        if (prompt && echo)
	        write(tty_fd, prompt, strlen(prompt));

        // Read character-by-character to avoid user-space buffering
        char ch;
        while (read(tty_fd, &ch, 1) == 1) {
            if (ch == '\n' || ch == '\r') {
                break;
            }
            pwd.push_back(ch);
    	    if (echo)
		        write(tty_fd, "*", 1);
        }

        // Print a newline to the terminal since Enter wasn't echoed
        if (echo)
	        write(tty_fd, "\n", 1);
    } catch (...) {
        close(tty_fd);
        throw;
    }

    close(tty_fd);

}





