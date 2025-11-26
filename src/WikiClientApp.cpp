#include "WikiClientApp.hpp"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>

namespace ffw {

int WikiClientApp::run(int argc, char** argv) {
    window_ = std::make_unique<Fl_Window>(800, 600, "fltk-fedwiki-client");
    window_->show(argc, argv);
    return Fl::run();
}

} // namespace ffw
