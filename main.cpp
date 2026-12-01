
#include <iostream>
#include <vector>
#include <cstddef>
#include "Algorithms.h"

namespace
{
    // Calculate the total enrollments of a list of courses.
    long long calculateTotalEnrollments(
        const std::vector<Course>& courses)
    {
        long long total = 0;

        for (const Course& course : courses)
        {
            total += course.enrollments;
        }

        return total;
    }

    // Print the original fields of a single course.
    void printCourse(const Course& course)
    {
        std::cout << course.id << " "
            << course.start << " "
            << course.finish << " "
            << course.enrollments << '\n';
    }

    // Print the number of selected courses, total enrollments,
    // and all selected courses in chronological order.
    void printSelectedCourses(
        const std::vector<Course>& courses)
    {
        std::cout << courses.size() << " "
            << calculateTotalEnrollments(courses)
            << '\n';

        for (const Course& course : courses)
        {
            printCourse(course);
        }
    }

    // Print the number of classrooms and their assigned courses.
    void printClassrooms(
        const std::vector<std::vector<Course>>& classrooms)
    {
        std::cout << classrooms.size() << '\n';

        // Print classrooms in the order they were opened.
        for (std::size_t i = 0; i < classrooms.size(); ++i)
        {
            for (const Course& course : classrooms[i])
            {
                // Classroom numbering starts from one.
                std::cout << i + 1 << " ";
                printCourse(course);
            }
        }
    }
}

int main()
{
    // Read the number of courses.
    std::size_t n = 0;

    if (!(std::cin >> n))
        return 0;

    // Store the original input courses.
    std::vector<Course> courses(n);

    // Read the four fields of each course.
    for (Course& course : courses)
    {
        std::cin >> course.id
            >> course.start
            >> course.finish
            >> course.enrollments;
    }

    // Create a copy to preserve the original input order.
    std::vector<Course> sortedCourses = courses;

    // Sort the copied courses by finish time.
    mergeSort(sortedCourses);

    // COUNT: maximize the number of compatible courses.
    std::vector<Course> selectedCount =
        selectCourses(sortedCourses);

    // ROOMS: allocate all courses using minimum classrooms.
    std::vector<std::vector<Course>> classrooms =
        allocateClassrooms(courses);

    // ENROLLMENTS: maximize total enrollments.
    std::vector<Course> selectedDP =
        selectCoursesDP(sortedCourses);

    // Print the COUNT results.
    std::cout << "COUNT\n";
    printSelectedCourses(selectedCount);

    // Print the ROOMS results.
    std::cout << "ROOMS\n";
    printClassrooms(classrooms);

    // Print the ENROLLMENTS results.
    std::cout << "ENROLLMENTS\n";
    printSelectedCourses(selectedDP);

    // End the program successfully.
    return 0;
}
