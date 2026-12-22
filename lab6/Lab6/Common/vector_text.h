#pragma once
#include <string>
#include <vector>

std::string VectorToText(const std::vector<double>& items);
bool TextToVector(const std::string& text, std::vector<double>& items);
