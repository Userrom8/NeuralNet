#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>

void display(const std::vector<float> &displayVector, std::string name = "output");
void display(const std::vector<std::vector<float>> &displayVector, std::string name = "output");
void display(const std::vector<std::vector<std::vector<float>>> &displayVector, std::string name = "output");

#endif