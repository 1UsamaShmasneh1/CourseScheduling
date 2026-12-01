
#pragma once

#include "Course.h"
#include <vector>
#include <cstddef>

// Merge sort
void mergeSort(std::vector<Course>& courses);

// Greedy course selection
std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses);

// Greedy classroom allocation
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses);

// Dynamic programming
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses);

// Exhaustive search for testing
std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses);

std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses);

long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses);
