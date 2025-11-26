#ifndef WIKICLIENTAPP_HPP
#define WIKICLIENTAPP_HPP

#include <FL/Fl_Window.H>
#include <memory>
#include <string>

class Fl_Menu_Bar;
class Fl_Box;
class Fl_Widget;

namespace ffw {

class WikiClientApp {
public:
    int run(int argc, char** argv);

private:
    void initializeUI(int width, int height);
    void setStatusText(const std::string& text);
    void setOnline(bool online);
    void handleOpen();
    void showAbout();
    void checkConnectivity();

    static void onMenuOpen(Fl_Widget*, void* userdata);
    static void onMenuCheckConnection(Fl_Widget*, void* userdata);
    static void onMenuAbout(Fl_Widget*, void* userdata);
    static void onMenuQuit(Fl_Widget*, void* userdata);

    std::unique_ptr<Fl_Window> window_;
    Fl_Menu_Bar* menu_bar_{nullptr};
    Fl_Box* status_bar_{nullptr};
    bool online_{true};
    std::string current_site_;
    std::string current_slug_;
};

} // namespace ffw

#endif // WIKICLIENTAPP_HPP
