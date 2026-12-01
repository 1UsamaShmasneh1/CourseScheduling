
#include "Algorithms.h"
#include <algorithm>

namespace
{
    enum class SortOrder
    {
        ByFinish,
        ByStart
    };

    // Compare two courses according to the selected order.
    bool comesBefore(const Course& a,
        const Course& b,
        SortOrder order)
    {
        if (order == SortOrder::ByFinish)
        {
            if (a.finish != b.finish)
                return a.finish < b.finish;

            if (a.start != b.start)
                return a.start < b.start;
        }
        else
        {
            if (a.start != b.start)
                return a.start < b.start;

            if (a.finish != b.finish)
                return a.finish < b.finish;
        }

        return a.id < b.id;
    }

    // Merge two sorted ranges.
    void mergeRanges(std::vector<Course>& courses,
        std::vector<Course>& buffer,
        std::size_t left,
        std::size_t mid,
        std::size_t right,
        SortOrder order)
    {
        std::size_t i = left;
        std::size_t j = mid;
        std::size_t k = left;

        while (i < mid && j < right)
        {
            if (comesBefore(courses[j], courses[i], order))
                buffer[k++] = courses[j++];
            else
                buffer[k++] = courses[i++];
        }

        while (i < mid)
            buffer[k++] = courses[i++];

        while (j < right)
            buffer[k++] = courses[j++];

        for (std::size_t index = left; index < right; ++index)
            courses[index] = buffer[index];
    }

    // Recursively divide, sort and merge.
    void mergeSortRecursive(std::vector<Course>& courses,
        std::vector<Course>& buffer,
        std::size_t left,
        std::size_t right,
        SortOrder order)
    {
        if (right - left <= 1)
            return;

        std::size_t mid = left + (right - left) / 2;

        mergeSortRecursive(courses, buffer, left, mid, order);
        mergeSortRecursive(courses, buffer, mid, right, order);

        mergeRanges(courses, buffer, left, mid, right, order);
    }

    // Shared implementation for both sorting orders.
    void mergeSortByOrder(std::vector<Course>& courses,
        SortOrder order)
    {
        std::vector<Course> buffer(courses.size());

        mergeSortRecursive(
            courses, buffer, 0, courses.size(), order);
    }
}

// Sort courses by finish time.
void mergeSort(std::vector<Course>& courses)
{
    mergeSortByOrder(courses, SortOrder::ByFinish);
}



// Select the maximum number of non-overlapping courses.
// The courses must be sorted by finish time.
std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses)
{
    std::vector<Course> selected;

    for (const Course& course : sortedCourses)
    {
        if (selected.empty() ||
            course.start >= selected.back().finish)
        {
            selected.push_back(course);
        }
    }

    return selected;
}



// Allocate all courses using the minimum number of classrooms.
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses)
{
    std::vector<Course> sortedCourses = courses;

    mergeSortByOrder(sortedCourses, SortOrder::ByStart);

    std::vector<std::vector<Course>> classrooms;

    for (const Course& course : sortedCourses)
    {
        std::size_t bestRoom = classrooms.size();

        for (std::size_t i = 0; i < classrooms.size(); ++i)
        {
            int lastFinish = classrooms[i].back().finish;

            if (lastFinish <= course.start)
            {
                if (bestRoom == classrooms.size() ||
                    lastFinish < classrooms[bestRoom].back().finish)
                {
                    bestRoom = i;
                }
            }
        }

        if (bestRoom == classrooms.size())
        {
            classrooms.push_back({ course });
        }
        else
        {
            classrooms[bestRoom].push_back(course);
        }
    }

    return classrooms;
}



// Select non-overlapping courses that maximize total enrollments.
// The courses must be sorted by finish time.
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses)
{
    const std::size_t n = sortedCourses.size();

    std::vector<long long> dp(n + 1, 0);

    std::vector<std::size_t> previousCompatible(n + 1, 0);

    for (std::size_t j = 1; j <= n; ++j)
    {
        const Course& course = sortedCourses[j - 1];

        std::size_t previous = j - 1;

        while (previous > 0 &&
            sortedCourses[previous - 1].finish > course.start)
        {
            --previous;
        }

        previousCompatible[j] = previous;

        long long include =
            course.enrollments + dp[previous];

        long long exclude = dp[j - 1];

        dp[j] = (include > exclude) ? include : exclude;
    }

    std::vector<Course> selected;

    std::size_t j = n;

    while (j > 0)
    {
        if (dp[j] > dp[j - 1])
        {
            selected.push_back(sortedCourses[j - 1]);

            j = previousCompatible[j];
        }
        else
        {
            --j;
        }
    }

    std::reverse(selected.begin(), selected.end());

    return selected;
}




namespace
{
    // Check whether two courses can share the same classroom.
    bool areCompatible(const Course& a, const Course& b)
    {
        return a.finish <= b.start ||
            b.finish <= a.start;
    }

    // Check whether all courses in a subset are compatible.
    bool isValidSubset(const std::vector<Course>& courses,
        std::size_t mask)
    {
        for (std::size_t i = 0; i < courses.size(); ++i)
        {
            if ((mask & (std::size_t{ 1 } << i)) == 0)
                continue;

            for (std::size_t j = i + 1; j < courses.size(); ++j)
            {
                if ((mask & (std::size_t{ 1 } << j)) != 0 &&
                    !areCompatible(courses[i], courses[j]))
                {
                    return false;
                }
            }
        }

        return true;
    }
}





// Find the maximum number of compatible courses by exhaustive search.
// This function is intended for testing with at most five courses.
std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses)
{
    std::size_t best = 0;

    const std::size_t subsetCount =
        std::size_t{ 1 } << courses.size();

    for (std::size_t mask = 0; mask < subsetCount; ++mask)
    {
        if (!isValidSubset(courses, mask))
            continue;

        std::size_t count = 0;

        for (std::size_t i = 0; i < courses.size(); ++i)
        {
            if ((mask & (std::size_t{ 1 } << i)) != 0)
                ++count;
        }

        if (count > best)
            best = count;
    }

    return best;
}




// Find the maximum total enrollments by exhaustive search.
// This function is intended for testing with at most five courses.
long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses)
{
    long long best = 0;

    const std::size_t subsetCount =
        std::size_t{ 1 } << courses.size();

    for (std::size_t mask = 0; mask < subsetCount; ++mask)
    {
        if (!isValidSubset(courses, mask))
            continue;

        long long total = 0;

        for (std::size_t i = 0; i < courses.size(); ++i)
        {
            if ((mask & (std::size_t{ 1 } << i)) != 0)
                total += courses[i].enrollments;
        }

        if (total > best)
            best = total;
    }

    return best;
}




namespace
{
    // Recursively examine all possible classroom partitions.
    void searchClassroomPartitions(
        const std::vector<Course>& courses,
        std::vector<std::size_t>& assignment,
        std::size_t index,
        std::size_t roomsUsed,
        std::size_t& best)
    {
        if (index == courses.size())
        {
            for (std::size_t i = 0; i < courses.size(); ++i)
            {
                for (std::size_t j = i + 1; j < courses.size(); ++j)
                {
                    if (assignment[i] == assignment[j] &&
                        !areCompatible(courses[i], courses[j]))
                    {
                        return;
                    }
                }
            }

            if (roomsUsed < best)
                best = roomsUsed;

            return;
        }

        for (std::size_t room = 0; room <= roomsUsed; ++room)
        {
            assignment[index] = room;

            std::size_t nextRoomsUsed =
                roomsUsed + (room == roomsUsed ? 1 : 0);

            searchClassroomPartitions(
                courses,
                assignment,
                index + 1,
                nextRoomsUsed,
                best);
        }
    }
}




// Find the minimum number of classrooms by exhaustive search.
// This function is intended for testing with at most five courses.
std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses)
{
    std::size_t best = courses.size();

    std::vector<std::size_t> assignment(courses.size(), 0);

    searchClassroomPartitions(
        courses,
        assignment,
        0,
        0,
        best);

    return best;
}
