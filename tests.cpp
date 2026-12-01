
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"
#include <random>
#include <sstream>
#include <tuple>

// Verify that all algorithms handle an empty input correctly.
TEST_CASE("Empty course list")
{
    std::vector<Course> courses;

    // Sorting an empty list must keep it empty.
    mergeSort(courses);
    CHECK(courses.empty());

    // Verify the three main algorithms.
    CHECK(selectCourses(courses).empty());
    CHECK(allocateClassrooms(courses).empty());
    CHECK(selectCoursesDP(courses).empty());

    // Verify the three exhaustive search algorithms.
    CHECK(optimalCountExhaustive(courses) == 0);
    CHECK(minClassroomsExhaustive(courses) == 0);
    CHECK(optimalEnrollmentsExhaustive(courses) == 0);
}

// Verify the sample provided in the assignment.
TEST_CASE("Assignment sample")
{
    // Create the original input courses.
    const std::vector<Course> courses =
    {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    // Create and sort a copy of the original input.
    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    // Execute the three main algorithms.
    const auto selected = selectCourses(sortedCourses);
    const auto classrooms = allocateClassrooms(courses);
    const auto selectedDP = selectCoursesDP(sortedCourses);

    // Verify the expected optimal course count.
    CHECK(selected.size() == 2);

    // Verify the expected minimum number of classrooms.
    CHECK(classrooms.size() == 2);

    // Verify the selected course and its enrollments.
    REQUIRE(selectedDP.size() == 1);
    CHECK(selectedDP[0].id == "Operating_Systems");
    CHECK(selectedDP[0].enrollments == 11);

    // Compare the results with independent exhaustive search.
    CHECK(selected.size() ==
        optimalCountExhaustive(courses));

    CHECK(classrooms.size() ==
        minClassroomsExhaustive(courses));

    CHECK(selectedDP[0].enrollments ==
        optimalEnrollmentsExhaustive(courses));
}




namespace
{
    // Compare all original fields of two courses.
    bool sameCourse(const Course& a, const Course& b)
    {
        return a.id == b.id &&
            a.start == b.start &&
            a.finish == b.finish &&
            a.enrollments == b.enrollments;
    }

    // Calculate the total enrollments of a course list.
    long long totalEnrollments(
        const std::vector<Course>& courses)
    {
        long long total = 0;

        for (const Course& course : courses)
        {
            total += course.enrollments;
        }

        return total;
    }

    // Verify that all returned courses exist in the original
    // input, preserve their fields and have unique identifiers.
    void checkOriginalRecords(
        const std::vector<Course>& result,
        const std::vector<Course>& original)
    {
        for (std::size_t i = 0; i < result.size(); ++i)
        {
            bool found = false;

            for (const Course& course : original)
            {
                if (sameCourse(result[i], course))
                {
                    found = true;
                    break;
                }
            }

            CHECK(found);

            // Reject duplicate course identifiers.
            for (std::size_t j = 0; j < i; ++j)
            {
                CHECK(result[i].id != result[j].id);
            }
        }
    }

    // Verify that a schedule contains valid original courses
    // in chronological order without overlapping times.
    void checkSchedule(
        const std::vector<Course>& result,
        const std::vector<Course>& original)
    {
        checkOriginalRecords(result, original);

        for (std::size_t i = 1; i < result.size(); ++i)
        {
            CHECK(result[i - 1].finish <= result[i].start);
        }

        // Independently check every pair for overlaps.
        for (std::size_t i = 0; i < result.size(); ++i)
        {
            for (std::size_t j = i + 1; j < result.size(); ++j)
            {
                bool compatible =
                    result[i].finish <= result[j].start ||
                    result[j].finish <= result[i].start;

                CHECK(compatible);
            }
        }
    }

    // Store the results of the three main algorithms.
    struct TestResults
    {
        std::vector<Course> count;
        std::vector<std::vector<Course>> rooms;
        std::vector<Course> enrollments;
    };

    // Execute and independently validate all main algorithms.
    TestResults verifyAlgorithms(
        const std::vector<Course>& courses)
    {
        // Create and sort a copy of the original input.
        std::vector<Course> sorted = courses;
        mergeSort(sorted);

        // Verify that sorting preserves every original course.
        CHECK(sorted.size() == courses.size());
        checkOriginalRecords(sorted, courses);

        // Verify all three sorting priorities.
        for (std::size_t i = 1; i < sorted.size(); ++i)
        {
            const Course& a = sorted[i - 1];
            const Course& b = sorted[i];

            bool ordered =
                std::tie(a.finish, a.start, a.id) <=
                std::tie(b.finish, b.start, b.id);

            CHECK(ordered);
        }

        // Execute the three optimization algorithms.
        TestResults result
        {
            selectCourses(sorted),
            allocateClassrooms(courses),
            selectCoursesDP(sorted)
        };

        // Validate COUNT and ENROLLMENTS schedules.
        checkSchedule(result.count, courses);
        checkSchedule(result.enrollments, courses);

        // Validate every classroom.
        std::vector<Course> allocated;

        for (const auto& room : result.rooms)
        {
            CHECK_FALSE(room.empty());
            checkSchedule(room, courses);

            allocated.insert(
                allocated.end(),
                room.begin(),
                room.end());
        }

        // Verify that every original course was assigned once.
        CHECK(allocated.size() == courses.size());
        checkOriginalRecords(allocated, courses);

        // Compare with exhaustive search only for small inputs.
        if (courses.size() <= 5)
        {
            CHECK(result.count.size() ==
                optimalCountExhaustive(courses));

            CHECK(result.rooms.size() ==
                minClassroomsExhaustive(courses));

            CHECK(totalEnrollments(result.enrollments) ==
                optimalEnrollmentsExhaustive(courses));
        }

        return result;
    }
}




// Verify that a single course is selected and allocated correctly.
TEST_CASE("Single course")
{
    const std::vector<Course> courses =
    {
        {"Algorithms", 540, 600, 42}
    };

    const auto result = verifyAlgorithms(courses);

    CHECK(result.count.size() == 1);
    CHECK(result.rooms.size() == 1);
    CHECK(result.enrollments.size() == 1);
    CHECK(totalEnrollments(result.enrollments) == 42);
}

// Verify that courses touching at their endpoints are compatible.
TEST_CASE("Adjacent courses")
{
    const std::vector<Course> courses =
    {
        {"C", 20, 30, 3},
        {"A", 0, 10, 1},
        {"B", 10, 20, 2}
    };

    const auto result = verifyAlgorithms(courses);

    CHECK(result.count.size() == 3);
    CHECK(result.rooms.size() == 1);
    CHECK(result.enrollments.size() == 3);
    CHECK(totalEnrollments(result.enrollments) == 6);
}

// Verify that overlapping courses require separate classrooms.
TEST_CASE("All courses overlap")
{
    const std::vector<Course> courses =
    {
        {"A", 0, 30, 5},
        {"B", 10, 40, 7},
        {"C", 20, 50, 9}
    };

    const auto result = verifyAlgorithms(courses);

    CHECK(result.count.size() == 1);
    CHECK(result.rooms.size() == 3);

    REQUIRE(result.enrollments.size() == 1);
    CHECK(result.enrollments[0].id == "C");
}

// Verify deterministic behavior when times and weights are equal.
TEST_CASE("Assignment ties")
{
    const std::vector<Course> courses =
    {
        {"Databases", 540, 600, 5},
        {"Algorithms", 540, 600, 5},
        {"Operating_Systems", 600, 660, 2}
    };

    const auto result = verifyAlgorithms(courses);

    REQUIRE(result.count.size() == 2);
    CHECK(result.count[0].id == "Algorithms");
    CHECK(result.count[1].id == "Operating_Systems");

    REQUIRE(result.rooms.size() == 2);
    REQUIRE(result.rooms[0].size() == 2);
    REQUIRE(result.rooms[1].size() == 1);

    CHECK(result.rooms[0][0].id == "Algorithms");
    CHECK(result.rooms[0][1].id == "Operating_Systems");
    CHECK(result.rooms[1][0].id == "Databases");

    REQUIRE(result.enrollments.size() == 2);
    CHECK(result.enrollments[0].id == "Algorithms");
    CHECK(result.enrollments[1].id == "Operating_Systems");
    CHECK(totalEnrollments(result.enrollments) == 7);
}

// Verify all three merge sort comparison priorities.
TEST_CASE("Merge sort comparison priorities")
{
    const std::vector<Course> courses =
    {
        {"Z", 5, 20, 1},
        {"B", 0, 20, 2},
        {"Later", 3, 25, 3},
        {"A", 0, 20, 4},
        {"First", 10, 15, 5}
    };

    verifyAlgorithms(courses);

    std::vector<Course> sorted = courses;
    mergeSort(sorted);

    REQUIRE(sorted.size() == 5);

    CHECK(sorted[0].id == "First");
    CHECK(sorted[1].id == "A");
    CHECK(sorted[2].id == "B");
    CHECK(sorted[3].id == "Z");
    CHECK(sorted[4].id == "Later");
}

// Verify that maximizing count differs from maximizing enrollments.
TEST_CASE("Different optimization objectives")
{
    const std::vector<Course> courses =
    {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    const auto result = verifyAlgorithms(courses);

    CHECK(result.count.size() == 2);
    CHECK(totalEnrollments(result.count) == 8);

    REQUIRE(result.enrollments.size() == 1);
    CHECK(result.enrollments[0].id == "Operating_Systems");
    CHECK(totalEnrollments(result.enrollments) == 11);
}

// Detect the incorrect previous-compatible-course algorithm.
TEST_CASE("Previous compatible course is not adjacent")
{
    const std::vector<Course> courses =
    {
        {"A", 0, 10, 8},
        {"B", 5, 20, 2},
        {"C", 10, 30, 9}
    };

    const auto result = verifyAlgorithms(courses);

    REQUIRE(result.enrollments.size() == 2);

    CHECK(result.enrollments[0].id == "A");
    CHECK(result.enrollments[1].id == "C");
    CHECK(totalEnrollments(result.enrollments) == 17);
}

// Verify that the earliest available classroom is preferred.
TEST_CASE("Reuse earliest available classroom")
{
    const std::vector<Course> courses =
    {
        {"A", 0, 20, 1},
        {"B", 5, 10, 1},
        {"C", 25, 30, 1},
        {"D", 30, 40, 1}
    };

    const auto result = verifyAlgorithms(courses);

    REQUIRE(result.rooms.size() == 2);
    REQUIRE(result.rooms[0].size() == 2);
    REQUIRE(result.rooms[1].size() == 2);

    CHECK(result.rooms[0][0].id == "A");
    CHECK(result.rooms[0][1].id == "D");

    CHECK(result.rooms[1][0].id == "B");
    CHECK(result.rooms[1][1].id == "C");
}

// Verify that enrollment totals use long long instead of int.
TEST_CASE("Large enrollment values")
{
    const std::vector<Course> courses =
    {
        {"A", 0, 10, 3000000000LL},
        {"B", 10, 20, 4000000000LL}
    };

    const auto result = verifyAlgorithms(courses);

    CHECK(result.count.size() == 2);
    CHECK(result.rooms.size() == 1);
    CHECK(result.enrollments.size() == 2);

    CHECK(totalEnrollments(result.count) == 7000000000LL);
    CHECK(totalEnrollments(result.enrollments) == 7000000000LL);
}



// Generate reproducible random inputs and compare the main
// algorithms against independent exhaustive search.
TEST_CASE("Randomized exhaustive comparison")
{
    // Use a fixed seed for reproducible testing.
    const unsigned int seed = 2026;
    std::mt19937 generator(seed);

    // Define the ranges used to generate course data.
    std::uniform_int_distribution<int> startDist(0, 8);
    std::uniform_int_distribution<int> durationDist(1, 5);
    std::uniform_int_distribution<int> enrollmentDist(1, 30);

    // Test input sizes from zero to five courses.
    for (std::size_t n = 0; n <= 5; ++n)
    {
        // Generate 100 inputs for each input size.
        for (int trial = 0; trial < 100; ++trial)
        {
            std::vector<Course> courses;

            // Generate a random list of courses.
            for (std::size_t i = 0; i < n; ++i)
            {
                int start = startDist(generator) * 10;
                int duration = durationDist(generator) * 10;

                courses.push_back(
                    {
                        "Course_" + std::to_string(i),
                        start,
                        start + duration,
                        enrollmentDist(generator)
                    });
            }

            // Prepare the complete input for failure diagnostics.
            std::ostringstream input;

            input << courses.size() << '\n';

            for (const Course& course : courses)
            {
                input << course.id << " "
                    << course.start << " "
                    << course.finish << " "
                    << course.enrollments << '\n';
            }

            const std::string inputText = input.str();

            // Display reproduction details if an assertion fails.
            INFO("Seed: " << seed);
            INFO("Input size: " << n);
            INFO("Trial: " << trial);
            INFO("Input:\n" << inputText);

            // Validate all algorithms and compare optimal results.
            verifyAlgorithms(courses);
        }
    }
}




// Verify that the main algorithms support more than five courses.
TEST_CASE("Input larger than exhaustive search limit")
{
    std::vector<Course> courses;

    // Create twelve courses in reverse chronological order.
    for (int slot = 5; slot >= 0; --slot)
    {
        int start = slot * 10;
        int finish = start + 10;

        courses.push_back(
            {
                "A" + std::to_string(slot),
                start,
                finish,
                1
            });

        courses.push_back(
            {
                "B" + std::to_string(slot),
                start,
                finish,
                10
            });
    }

    REQUIRE(courses.size() == 12);

    // Validate the solutions without using exhaustive search.
    const auto result = verifyAlgorithms(courses);

    CHECK(result.count.size() == 6);
    CHECK(result.rooms.size() == 2);
    CHECK(result.enrollments.size() == 6);
    CHECK(totalEnrollments(result.enrollments) == 60);
}
