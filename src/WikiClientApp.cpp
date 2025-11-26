#include "WikiClientApp.hpp"

#include "Log.hpp"

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Window.H>
#include <FL/fl_ask.H>

namespace ffw {

int WikiClientApp::run(int argc, char** argv) {
    constexpr int width = 800;
    constexpr int height = 600;

    window_ = std::make_unique<Fl_Window>(width, height, "fltk-fedwiki-client");

    initializeUI(width, height);
    setOnline(true);
    setStatusText("Ready");

    logInfo("Application started");

    window_->end();
    window_->show(argc, argv);
    const int result = Fl::run();

    logInfo("Application exited");
    return result;
}

void WikiClientApp::initializeUI(int width, int height) {
    constexpr int menu_height = 25;
    constexpr int status_height = 24;

    menu_bar_ = new Fl_Menu_Bar(0, 0, width, menu_height);
    menu_bar_->add("&File/&Open...", FL_COMMAND + 'o', &WikiClientApp::onMenuOpen, this);
    menu_bar_->add("&File/&Check Connection", 0, &WikiClientApp::onMenuCheckConnection, this);
    menu_bar_->add("&File/&Quit", FL_COMMAND + 'q', &WikiClientApp::onMenuQuit, this);
    menu_bar_->add("&Help/&About", 0, &WikiClientApp::onMenuAbout, this);

    const int status_y = height - status_height;
    status_bar_ = new Fl_Box(FL_DOWN_BOX, 0, status_y, width, status_height, "Ready");
    status_bar_->labelsize(12);
}

void WikiClientApp::setStatusText(const std::string& text) {
    if (!status_bar_) {
        return;
    }
    status_bar_->copy_label(text.c_str());
    status_bar_->redraw_label();
}

void WikiClientApp::setOnline(bool online) {
    online_ = online;
    if (!status_bar_) {
        return;
    }
    status_bar_->color(online_ ? FL_BACKGROUND_COLOR : FL_RED);
    status_bar_->labelcolor(online_ ? FL_FOREGROUND_COLOR : FL_WHITE);
    status_bar_->redraw();
}

void WikiClientApp::handleOpen() {
    const char* site_input = fl_input("Site (e.g. http://localhost:3000):", current_site_.c_str());
    if (!site_input) {
        setStatusText("Open cancelled");
        return;
    }
    const char* slug_input = fl_input("Page slug:", current_slug_.c_str());
    if (!slug_input) {
        setStatusText("Open cancelled");
        return;
    }

    current_site_ = site_input;
    current_slug_ = slug_input;

    const std::string msg = "Requested open: " + current_site_ + " / " + current_slug_;
    setStatusText(msg);
    logInfo(msg);

    // Placeholder for future fetch/render logic.
}

void WikiClientApp::showAbout() {
    const char* title = "fltk-fedwiki-client";
    fl_message_title(title);
    fl_message("%s\nA desktop Federated Wiki client (prototype).", title);
}

void WikiClientApp::checkConnectivity() {
    setStatusText("Checking connection...");
    // TODO: replace with real HTTP connectivity test.
    const bool reachable = true;
    setOnline(reachable);
    setStatusText(reachable ? "Online" : "Offline");
    logInfo(reachable ? "Connectivity check: online" : "Connectivity check: offline");
}

void WikiClientApp::onMenuOpen(Fl_Widget*, void* userdata) {
    auto* app = static_cast<WikiClientApp*>(userdata);
    if (!app) {
        return;
    }
    app->handleOpen();
}

void WikiClientApp::onMenuCheckConnection(Fl_Widget*, void* userdata) {
    auto* app = static_cast<WikiClientApp*>(userdata);
    if (!app) {
        return;
    }
    app->checkConnectivity();
}

void WikiClientApp::onMenuAbout(Fl_Widget*, void* userdata) {
    auto* app = static_cast<WikiClientApp*>(userdata);
    if (!app) {
        return;
    }
    app->showAbout();
}

void WikiClientApp::onMenuQuit(Fl_Widget*, void*) {
    Fl::first_window()->hide();
}

} // namespace ffw
