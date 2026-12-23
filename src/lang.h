#pragma once
// Second text language. Everything is written and compared in English; only what is drawn goes through tr().
#include <string>
#include <vector>
#include <cstdint>
namespace lang {
extern bool on;            // the chosen language is not English
extern int loaded;         // texts known, all files together
void add(const std::string& text);            // lines: english <tab> translation, or 16 hex digits of key() <tab> translation
uint64_t key(const std::string& english);     // spaces at the ends and doubled ones do not count
const std::string& tr(const std::string& s);  // s itself when there is nothing for it
}
