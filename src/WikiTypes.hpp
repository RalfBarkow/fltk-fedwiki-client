#ifndef WIKITYPES_HPP
#define WIKITYPES_HPP

#include <string>
#include <vector>

namespace ffw {

struct StoryItem {
    std::string type;
    std::string text;
};

struct WikiPage {
    std::string site;
    std::string slug;
    std::string title;
    std::vector<StoryItem> story;
};

} // namespace ffw

#endif // WIKITYPES_HPP
