#include <FL/Fl.H>
#include <FL/Fl_Window.H>

// Minimal stub so Codex sees some structure.
int main(int argc, char** argv) {
    Fl_Window window(800, 600, "fltk-fedwiki-client");
    window.show(argc, argv);
    return Fl::run();
}
