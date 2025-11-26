#include "WikiClientApp.hpp"

#include "Log.hpp"

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Window.H>

namespace ffw {

int WikiClientApp::run(int argc, char** argv) {
    constexpr int width = 800;
    constexpr int height = 600;
    constexpr int menu_height = 25;
    constexpr int status_height = 24;

    window_ = std::make_unique<Fl_Window>(width, height, "fltk-fedwiki-client");

    menu_bar_ = new Fl_Menu_Bar(0, 0, width, menu_height);
    menu_bar_->add("&File/&Quit", FL_COMMAND + 'q', [](Fl_Widget*, void*) {
        Fl::first_window()->hide();
    });

    const int status_y = height - status_height;
    status_bar_ = new Fl_Box(FL_DOWN_BOX, 0, status_y, width, status_height, "Ready");
    status_bar_->labelsize(12);

    logInfo("Application started");

    window_->end();
    window_->show(argc, argv);
    const int result = Fl::run();

    logInfo("Application exited");
    return result;
}

} // namespace ffw
