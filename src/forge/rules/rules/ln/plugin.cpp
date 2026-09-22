/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗ 
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 23/09/2026 by @author Tsukini

File Name:
##  @file plugin.cpp

File Description:
##  You know, I don t think there are good or bad descriptions,
##  for me, life is all about functions...
\**************************************************************/

#define _Exception
#define _Attribute
#include <utils/utils.hpp>
#include "forge/rules/rules/LnRule.hpp"
#include <libconfig.h++>
#include <algorithm>
#include <string>
#include <vector>

_hot _nodiscard static std::vector<std::string> splitLines(const std::string& content)
{
    std::vector<std::string> lines;
    std::size_t start = 0;

    while (start <= content.size()) {
        std::size_t end = content.find('\n', start);
        if (end == std::string::npos) {
            lines.emplace_back(content.substr(start));
            break;
        }
        lines.emplace_back(content.substr(start, end - start));
        start = end + 1;
    }
    return lines;
}

_hot _nodiscard static std::string joinLines(const std::vector<std::string>& lines)
{
    std::string result;

    for (std::size_t i = 0; i < lines.size(); ++i) {
        result += lines[i];
        if (i + 1 < lines.size())
            result += '\n';
    }
    return result;
}

void forge::rules::LnRule::load(const libconfig::Setting& s)
{
    // head
    if (s.exists("head")) {
        if (s["head"].getType() != libconfig::Setting::TypeInt) _unlikely {
            throw utils::exception::ErrorException(utils::exception::ExternalCode::Rules, s["head"].getPath() + ": the head value must be an integer");
        }
        this->_head = static_cast<int>(s["head"]);
    }

    // tail
    if (s.exists("tail")) {
        if (s["tail"].getType() != libconfig::Setting::TypeInt) _unlikely {
            throw utils::exception::ErrorException(utils::exception::ExternalCode::Rules, s["tail"].getPath() + ": the tail value must be an integer");
        }
        this->_tail = static_cast<int>(s["tail"]);
    }
}

_hot void forge::rules::LnRule::format(_unused const std::string& bin, std::string& content)
{
    if (!this->_head && !this->_tail) return;

    // init vars
    std::vector<std::string> lines = splitLines(content);

    // head: pos -> keep first n lines | neg -> remove first |n| lines
    if (this->_head) {
        int head = *this->_head;

        if (head >= 0) {
            if (static_cast<std::size_t>(head) < lines.size())
                lines.resize(static_cast<std::size_t>(head));
        } else {
            std::size_t drop = std::min(lines.size(), static_cast<std::size_t>(-head));
            lines.erase(lines.begin(), lines.begin() + static_cast<long>(drop));
        }
    }

    // tail: pos -> keep last n lines | neg -> remove last |n| lines
    if (this->_tail) {
        int tail = *this->_tail;

        if (tail >= 0) {
            std::size_t keep = static_cast<std::size_t>(tail);
            if (keep < lines.size())
                lines.erase(lines.begin(), lines.end() - static_cast<long>(keep));
        } else {
            std::size_t drop = std::min(lines.size(), static_cast<std::size_t>(-tail));
            lines.resize(lines.size() - drop);
        }
    }

    // store the result
    content = joinLines(lines);
}
