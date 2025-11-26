#ifndef WIKICLIENTAPP_HPP
#define WIKICLIENTAPP_HPP

#include <FL/Fl_Window.H>
#include <memory>

namespace ffw {

class WikiClientApp {
public:
    int run(int argc, char** argv);

private:
    std::unique_ptr<Fl_Window> window_;
};

} // namespace ffw

#endif // WIKICLIENTAPP_HPP
