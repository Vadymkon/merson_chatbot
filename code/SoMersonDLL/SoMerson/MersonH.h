#pragma once
#include "pch.h"
#include <string>
#include "../../AnalyserSTART/AnalyserSTART/AnalyserSTART.cpp"

_declspec (dllexport) int takedata();

_declspec (dllexport) std::string MakeAnswerTo(std::string message, int talkative, int betterfind, bool IsStartDialog);

_declspec (dllexport) bool isABOBA(std::string message);

_declspec (dllexport) bool is01(std::string message);

_declspec (dllexport) std::string bark();

_declspec (dllexport) bool chto(std::string message);