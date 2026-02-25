#ifndef UTILS_H
#define UTILS_H

#include <string>

void writeFile(const std::string &path, const std::string &value);
bool fileExists(const std::string &path);

#endif