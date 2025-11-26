#ifndef WIKICLIENTAPP_HPP
#define WIKICLIENTAPP_HPP

#include <FL/Fl_Window.H>
#include <memory>

class Fl_Menu_Bar;
class Fl_Box;

namespace ffw {

class WikiClientApp {
public:
    int run(int argc, char** argv);

private:
    std::unique_ptr<Fl_Window> window_;
    Fl_Menu_Bar* menu_bar_{nullptr};
    Fl_Box* status_bar_{nullptr};
};

} // namespace ffw

#endif // WIKICLIENTAPP_HPP
