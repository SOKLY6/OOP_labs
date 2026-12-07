#include <gtest/gtest.h>

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "interface.h"
#include "route_criterion.h"

namespace {

void fill_tree(RouteTree& tree) {
    tree.insert(Route("Лесной", 12, 2.5));
    tree.insert(Route("Парковый", 5, 1));
    tree.insert(Route("Горный", 20, 5));
    tree.insert(Route("Речной", 8, 1.5));
    tree.insert(Route("Озёрный", 15, 3));
    tree.insert(Route("Дальний", 25, 6));
}

void expect_keys(const RouteSelection& selection, const double* keys, std::size_t count) {
    ASSERT_EQ(selection.size(), count);
    for (std::size_t i = 0; i < count; ++i) {
        auto route = selection.at(i).lock();
        ASSERT_TRUE(route);
        EXPECT_DOUBLE_EQ(route->GetLength(), keys[i]);
    }
}

// Возвращает потоки на место даже при исключении или провале ASSERT.
class ConsoleInput final {
    private:
        std::istringstream input_;
        std::ostringstream output_;
        std::streambuf* old_input_;
        std::streambuf* old_output_;

    public:
        explicit ConsoleInput(const std::string& text)
            : input_(text), old_input_(std::cin.rdbuf(input_.rdbuf())),
              old_output_(std::cout.rdbuf(output_.rdbuf())) {}

        ~ConsoleInput() {
            std::cin.rdbuf(this->old_input_);
            std::cout.rdbuf(this->old_output_);
        }
};

}

TEST(RouteTest, ValuesComparisonLifetimeAndInput) {
    ASSERT_EQ(Route::GetAliveCount(), 0u);
    {
        Route route("Лесной", 12, 2.5);
        Route key(12);
        EXPECT_EQ(route.GetName(), "Лесной");
        EXPECT_DOUBLE_EQ(route.GetTime(), 2.5);
        EXPECT_TRUE(route == key);
        EXPECT_FALSE(route < key);
        EXPECT_FALSE(key < route);
        EXPECT_TRUE(Route(8) < route);
        EXPECT_TRUE(route < Route(12.000000000001));
        EXPECT_EQ(key.GetName(), "");
        EXPECT_DOUBLE_EQ(key.GetTime(), 0);

        Route copy(route);
        Route moved(std::move(copy));
        EXPECT_EQ(Route::GetAliveCount(), 4u);
        EXPECT_EQ(moved.GetName(), "Лесной");
        EXPECT_DOUBLE_EQ(copy.GetLength(), 0);
        copy = route;
        moved = std::move(copy);
        EXPECT_EQ(Route::GetAliveCount(), 4u);
        EXPECT_DOUBLE_EQ(moved.GetTime(), 2.5);

        EXPECT_THROW(Route(-1), std::invalid_argument);
        EXPECT_THROW(Route("Bad", 1, -1), std::invalid_argument);
        EXPECT_THROW(Route{std::numeric_limits<double>::quiet_NaN()}, std::invalid_argument);
        EXPECT_THROW(Route{std::numeric_limits<double>::infinity()}, std::invalid_argument);
        EXPECT_EQ(Route::GetAliveCount(), 4u);

        const char* bad_inputs[] = {"Новый\n8\n-1\n", "Новый\n8\noops\n",
                                    "Новый\n8xyz\n", "   \n", "Новый\n8\n"};
        for (const char* text : bad_inputs) {
            ConsoleInput input(text);
            EXPECT_THROW(input_route(route), std::invalid_argument);
            EXPECT_EQ(route.GetName(), "Лесной");
            EXPECT_DOUBLE_EQ(route.GetLength(), 12);
            EXPECT_DOUBLE_EQ(route.GetTime(), 2.5);
        }
        {
            ConsoleInput input("Новый маршрут\n8\n1.5\n");
            EXPECT_NO_THROW(input_route(route));
        }
        EXPECT_EQ(route.GetName(), "Новый маршрут");
        EXPECT_DOUBLE_EQ(route.GetLength(), 8);
        EXPECT_DOUBLE_EQ(route.GetTime(), 1.5);
        std::ostringstream out;
        out << route;
        EXPECT_EQ(out.str(), "Новый маршрут 8 1.5");
    }
    EXPECT_EQ(Route::GetAliveCount(), 0u);
}

TEST(TreeTest, EmptyTree) {
    RouteTree tree;
    EXPECT_TRUE(tree.empty());
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_FALSE(tree.find(Route(5)).lock());
    EXPECT_FALSE(tree.remove(Route(5)));
    EXPECT_TRUE(tree.select(AllRoutesCriterion()).empty());
    EXPECT_TRUE(tree.select(LengthCriterion(10)).empty());
    std::ostringstream out;
    tree.print(out);
    tree.print(out, true);
    EXPECT_TRUE(out.str().empty());
    EXPECT_NO_THROW(tree.clear());
}

TEST(TreeTest, InsertDuplicateAndHeight) {
    RouteTree tree;
    EXPECT_TRUE(tree.insert(Route("Лесной", 12, 2.5)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    EXPECT_FALSE(tree.insert(Route("Другой", 12, 7)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.find(Route(12)).lock()->GetName(), "Лесной");
    EXPECT_TRUE(tree.insert(Route("Парковый", 5, 1)));
    EXPECT_TRUE(tree.insert(Route("Горный", 20, 5)));
    EXPECT_TRUE(tree.insert(Route("Речной", 8, 1.5)));
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_EQ(tree.height(), 3u);
    const double expected[] = {5, 8, 12, 20};
    expect_keys(tree.select(AllRoutesCriterion()), expected, 4);
}

TEST(TreeTest, FindActualRecordAndMissingKeys) {
    RouteTree tree;
    fill_tree(tree);
    const RouteTree& view = tree;
    auto found = view.find(Route(12));
    {
        auto route = found.lock();
        ASSERT_TRUE(route);
        EXPECT_EQ(route->GetName(), "Лесной");
        EXPECT_DOUBLE_EQ(route->GetTime(), 2.5);
    }
    auto missing = view.find(Route(11));
    EXPECT_TRUE(missing.expired());
    EXPECT_EQ(missing.use_count(), 0);
    EXPECT_TRUE(tree.remove(Route(12)));
    EXPECT_FALSE(view.find(Route(12)).lock());
    EXPECT_TRUE(found.expired());
    EXPECT_FALSE(tree.remove(Route(12)));
    EXPECT_FALSE(tree.remove(Route(100)));
    EXPECT_EQ(tree.size(), 5u);
}

TEST(TreeTest, ForwardAndReverseTraversal) {
    RouteTree tree;
    fill_tree(tree);
    std::ostringstream forward, reverse;
    tree.print(forward);
    tree.print(reverse, true);
    EXPECT_EQ(forward.str(), "Парковый 5 1\nРечной 8 1.5\nЛесной 12 2.5\n"
                             "Озёрный 15 3\nГорный 20 5\nДальний 25 6\n");
    EXPECT_EQ(reverse.str(), "Дальний 25 6\nГорный 20 5\nОзёрный 15 3\n"
                             "Лесной 12 2.5\nРечной 8 1.5\nПарковый 5 1\n");
}

TEST(TreeTest, RemoveLeafAndLastRoot) {
    RouteTree tree;
    fill_tree(tree);
    auto removed = tree.find(Route(8));
    EXPECT_TRUE(tree.remove(Route(8)));
    EXPECT_TRUE(removed.expired());
    EXPECT_EQ(tree.size(), 5u);
    const double expected[] = {5, 12, 15, 20, 25};
    expect_keys(tree.select(AllRoutesCriterion()), expected, 5);
    tree.clear();
    tree.insert(Route("Один", 5, 1));
    EXPECT_TRUE(tree.remove(Route(5)));
    EXPECT_TRUE(tree.empty());
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_TRUE(tree.select(AllRoutesCriterion()).empty());
}

TEST(TreeTest, RemoveNodeWithOneChild) {
    RouteTree tree;
    fill_tree(tree);
    auto child = tree.find(Route(8));
    EXPECT_TRUE(tree.remove(Route(5)));
    EXPECT_EQ(tree.size(), 5u);
    const double expected[] = {8, 12, 15, 20, 25};
    expect_keys(tree.select(AllRoutesCriterion()), expected, 5);
    EXPECT_FALSE(child.expired());

    for (double child_key : {5.0, 20.0}) {
        tree.clear();
        tree.insert(Route(12));
        tree.insert(Route(child_key));
        EXPECT_TRUE(tree.remove(Route(12)));
        EXPECT_EQ(tree.size(), 1u);
        EXPECT_EQ(tree.height(), 1u);
        expect_keys(tree.select(AllRoutesCriterion()), &child_key, 1);
    }
}

TEST(TreeTest, RemoveTwoChildrenPreservesSuccessorIdentity) {
    RouteTree tree;
    const double keys[] = {12, 5, 20, 15, 17, 25};
    for (double key : keys) {
        tree.insert(Route(key));
    }
    auto removed = tree.find(Route(12));
    auto successor = tree.find(Route(15));
    const Route* address = successor.lock().get();
    RouteSelection old = tree.select(AllRoutesCriterion());
    EXPECT_TRUE(tree.remove(Route(12)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_TRUE(removed.expired());
    EXPECT_EQ(tree.find(Route(15)).lock().get(), address);
    EXPECT_EQ(successor.lock().get(), address);
    EXPECT_TRUE(old.at(1).expired());
    EXPECT_FALSE(old.at(2).expired());
    const double expected[] = {5, 15, 17, 20, 25};
    expect_keys(tree.select(AllRoutesCriterion()), expected, 5);

    // У преемника нет левого ребёнка: он сразу справа от удаляемого узла.
    EXPECT_TRUE(tree.remove(Route(20)));
    const double after[] = {5, 15, 17, 25};
    expect_keys(tree.select(AllRoutesCriterion()), after, 4);
    EXPECT_EQ(tree.size(), 4u);
}

TEST(TreeTest, CriteriaBoundaryAndUnchangedTree) {
    RouteTree tree;
    fill_tree(tree);
    const RouteTree& view = tree;
    std::ostringstream before, after;
    view.print(before);
    std::size_t height = view.height();
    LengthCriterion criterion(15);
    RouteSelection selected = view.select(criterion);
    const double expected[] = {5, 8, 12};
    expect_keys(selected, expected, 3);
    EXPECT_EQ(selected.at(0).lock()->GetName(), "Парковый");
    EXPECT_EQ(view.select(AllRoutesCriterion()).size(), 6u);
    EXPECT_TRUE(view.select(LengthCriterion(5)).empty());
    EXPECT_TRUE(view.select(LengthCriterion(0)).empty());
    view.print(after);
    EXPECT_EQ(after.str(), before.str());
    EXPECT_EQ(view.size(), 6u);
    EXPECT_EQ(view.height(), height);
    EXPECT_THROW(LengthCriterion(-1), std::invalid_argument);
    EXPECT_THROW(LengthCriterion{std::numeric_limits<double>::quiet_NaN()}, std::invalid_argument);
}

TEST(SelectionTest, EmptyGrowthAndBounds) {
    RouteSelection selection;
    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.capacity(), 0u);
    EXPECT_THROW(selection.at(0), std::out_of_range);
    RouteTree tree;
    fill_tree(tree);
    auto route = tree.find(Route(12));
    const std::size_t capacities[] = {1, 2, 4, 4, 8};
    for (std::size_t i = 0; i < 5; ++i) {
        selection.add(route);
        EXPECT_EQ(selection.size(), i + 1);
        EXPECT_EQ(selection.capacity(), capacities[i]);
        EXPECT_EQ(selection.at(i).lock().get(), route.lock().get());
    }
    EXPECT_EQ(route.use_count(), 1);
    EXPECT_THROW(selection.at(selection.size()), std::out_of_range);
    EXPECT_THROW(selection.at(static_cast<std::size_t>(-1)), std::out_of_range);
}

TEST(SelectionTest, CopyHasOwnArrayAndSharedObservers) {
    RouteTree tree;
    fill_tree(tree);
    RouteSelection original = tree.select(LengthCriterion(15));
    RouteSelection copy(original);
    RouteSelection assigned = tree.select(AllRoutesCriterion());
    assigned = original;
    const RouteSelection& alias = original;
    original = alias;
    copy.add(tree.find(Route(20)));
    EXPECT_EQ(copy.size(), 4u);
    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(assigned.size(), 3u);
    const double expected[] = {5, 8, 12};
    expect_keys(original, expected, 3);
    expect_keys(assigned, expected, 3);
    EXPECT_TRUE(tree.remove(Route(8)));
    EXPECT_TRUE(original.at(1).expired());
    EXPECT_TRUE(copy.at(1).expired());
    EXPECT_TRUE(assigned.at(1).expired());
    copy = RouteSelection();
    EXPECT_EQ(original.size(), 3u);
    RouteSelection empty;
    RouteSelection empty_copy(empty);
    EXPECT_TRUE(empty_copy.empty());
    assigned = empty;
    EXPECT_TRUE(assigned.empty());
}

TEST(SelectionTest, MoveAndReuseSource) {
    RouteTree tree;
    fill_tree(tree);
    RouteSelection source = tree.select(LengthCriterion(15));
    std::size_t capacity = source.capacity();
    RouteSelection moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);
    EXPECT_THROW(source.at(0), std::out_of_range);
    RouteSelection target = tree.select(AllRoutesCriterion());
    target = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0u);
    EXPECT_EQ(target.capacity(), capacity);
    const double expected[] = {5, 8, 12};
    expect_keys(target, expected, 3);
    RouteSelection& alias = target;
    target = std::move(alias);
    expect_keys(target, expected, 3);
    source.add(tree.find(Route(20)));
    EXPECT_EQ(source.size(), 1u);
    EXPECT_EQ(target.size(), 3u);
    RouteSelection empty;
    target = std::move(empty);
    EXPECT_TRUE(target.empty());
}

TEST(TreeTest, MoveKeepsRecordsAndEmptiesSource) {
    RouteTree source;
    fill_tree(source);
    RouteSelection selection = source.select(AllRoutesCriterion());
    const Route* address = selection.at(0).lock().get();
    RouteTree moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.height(), 0u);
    RouteTree target;
    target.insert(Route(100));
    auto replaced = target.find(Route(100));
    target = std::move(moved);
    EXPECT_TRUE(replaced.expired());
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.height(), 0u);
    EXPECT_EQ(target.size(), 6u);
    EXPECT_EQ(target.find(Route(5)).lock().get(), address);
    RouteTree& alias = target;
    target = std::move(alias);
    EXPECT_EQ(target.size(), 6u);
    EXPECT_FALSE(selection.at(0).expired());
    EXPECT_TRUE(source.insert(Route(1)));
    EXPECT_EQ(source.size(), 1u);
    RouteTree empty;
    target = std::move(empty);
    EXPECT_TRUE(target.empty());
    EXPECT_TRUE(selection.at(0).expired());
}

TEST(TreeTest, LifetimeClearAndTemporaryOwner) {
    ASSERT_EQ(Route::GetAliveCount(), 0u);
    RouteSelection selection;
    {
        RouteTree tree;
        fill_tree(tree);
        EXPECT_EQ(Route::GetAliveCount(), 6u);
        selection = tree.select(AllRoutesCriterion());
        EXPECT_TRUE(tree.remove(Route(12)));
        EXPECT_EQ(Route::GetAliveCount(), 5u);
        EXPECT_TRUE(selection.at(2).expired());

        auto observer = tree.find(Route(5));
        auto owner = observer.lock();
        EXPECT_TRUE(tree.remove(Route(5)));
        EXPECT_FALSE(observer.expired());
        EXPECT_EQ(Route::GetAliveCount(), 5u);
        owner.reset();
        EXPECT_TRUE(observer.expired());
        EXPECT_EQ(Route::GetAliveCount(), 4u);
        tree.clear();
        tree.clear();
        EXPECT_EQ(Route::GetAliveCount(), 0u);
        EXPECT_EQ(tree.size(), 0u);
        EXPECT_EQ(tree.height(), 0u);
        fill_tree(tree);
        selection = tree.select(AllRoutesCriterion());
    }
    EXPECT_EQ(Route::GetAliveCount(), 0u);
    EXPECT_EQ(selection.size(), 6u);
    for (std::size_t i = 0; i < selection.size(); ++i) {
        EXPECT_TRUE(selection.at(i).expired());
    }
}

TEST(SelectionTest, ExpiredEntryKeepsSizeAndPrintsSafely) {
    RouteTree tree;
    fill_tree(tree);
    RouteSelection selection = tree.select(LengthCriterion(15));
    EXPECT_TRUE(tree.remove(Route(12)));
    EXPECT_EQ(selection.size(), 3u);
    EXPECT_FALSE(selection.at(0).expired());
    EXPECT_FALSE(selection.at(1).expired());
    EXPECT_FALSE(selection.at(2).lock());
    std::ostringstream out;
    out << selection;
    EXPECT_EQ(out.str(), "3\nПарковый 5 1\nРечной 8 1.5\n[маршрут удалён]\n");
    std::ostringstream empty;
    empty << RouteSelection();
    EXPECT_EQ(empty.str(), "0\n");
}
