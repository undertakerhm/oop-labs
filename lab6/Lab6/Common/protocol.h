#pragma once
#include "framework.h"

#define MANAGER_CLASS L"Lab6ManagerWindow"
#define OBJECT2_CLASS L"Lab6Object2Window"
#define OBJECT3_CLASS L"Lab6Object3Window"

#define COPY_PARAMS 1

#define WM_LAB6_GENERATE (WM_APP + 1)
#define WM_LAB6_VECTOR_READY (WM_APP + 2)
#define WM_LAB6_SORT (WM_APP + 3)
#define WM_LAB6_SORT_READY (WM_APP + 4)

const int MAX_VECTOR_SIZE = 10000;

struct VectorParams
{
    int n;
    double minValue;
    double maxValue;
};
