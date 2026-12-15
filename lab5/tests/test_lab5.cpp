#include "criterion.hpp"
#include "product.hpp"
#include "selection.hpp"
#include "tree.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

Tree makeBalancedTree() {
    Tree tree;
    tree.insert(Product("Delta", "Cat2", 400.0));
    tree.insert(Product("Bravo", "Cat2", 200.0));
    tree.insert(Product("Foxtrot", "Cat2", 600.0));
    tree.insert(Product("Alpha", "Cat1", 100.0));
    tree.insert(Product("Charlie", "Cat1", 300.0));
    tree.insert(Product("Echo", "Cat1", 500.0));
    tree.insert(Product("Golf", "Cat2", 700.0));
    return tree;
}

std::vector<double> pricesInOrder(const Tree& tree) {
    const Selection all = tree.select(AllCriterion{});
    std::vector<double> prices;
    prices.reserve(all.size());

    for (std::size_t i = 0; i < all.size(); ++i) {
        const std::shared_ptr<const Product> record = all[i].lock();
        EXPECT_TRUE(record) << "record " << i << " is expired";
        if (record) {
            prices.push_back(record->getPrice());
        }
    }

    return prices;
}

std::vector<double> pricesFromPrint(const Tree& tree, bool reverse) {
    std::ostringstream out;
    if (reverse) {
        tree.printReverseOrder(out);
    } else {
        tree.printInOrder(out);
    }

    std::istringstream in(out.str());
    std::vector<double> prices;
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        const std::size_t pos = line.rfind(' ');
        if (pos != std::string::npos) {
            prices.push_back(std::stod(line.substr(pos + 1)));
        }
    }

    return prices;
}

}

TEST(ProductContract, RejectsInvalidPrice) {
    EXPECT_THROW(Product("Bad", "Cat", -0.01), std::invalid_argument);
    EXPECT_THROW(Product("Bad", "Cat", std::numeric_limits<double>::infinity()),
                 std::invalid_argument);
    EXPECT_THROW(Product("Bad", "Cat", std::numeric_limits<double>::quiet_NaN()),
                 std::invalid_argument);
}

TEST(ProductContract, ComparisonUsesOnlyPrice) {
    const Product first("First", "Cat1", 100.0);
    const Product samePrice("Second", "Cat2", 100.0);
    const Product moreExpensive("Third", "Cat1", 200.0);

    EXPECT_FALSE(first < samePrice);
    EXPECT_FALSE(samePrice < first);
    EXPECT_TRUE(first == samePrice);

    EXPECT_TRUE(first < moreExpensive);
    EXPECT_FALSE(moreExpensive < first);
    EXPECT_FALSE(first == moreExpensive);
}

TEST(ProductContract, KeyOnlyRecordComparesByPrice) {
    const Product stored("Stored", "Cat", 300.0);
    const Product key(300.0);

    EXPECT_EQ(key.getName(), "");
    EXPECT_EQ(key.getCategory(), "");
    EXPECT_FALSE(key < stored);
    EXPECT_FALSE(stored < key);
    EXPECT_TRUE(key == stored);
}

TEST(TreeTest, EmptyTreeBasics) {
    Tree tree;

    EXPECT_TRUE(tree.empty());
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_TRUE(tree.find(Product(1.0)).expired());
    EXPECT_FALSE(tree.remove(Product(1.0)));
}

TEST(TreeTest, InsertIncreasesSizeAndRejectsDuplicateKey) {
    Tree tree;

    EXPECT_TRUE(tree.insert(Product("Alpha", "Cat1", 100.0)));
    EXPECT_EQ(tree.size(), 1u);

    EXPECT_FALSE(tree.insert(Product("Duplicate", "Cat2", 100.0)));
    EXPECT_EQ(tree.size(), 1u);

    EXPECT_TRUE(tree.insert(Product("Bravo", "Cat1", 200.0)));
    EXPECT_EQ(tree.size(), 2u);
}

TEST(TreeTest, FindReturnsStoredRecordNotTheKey) {
    Tree tree;
    ASSERT_TRUE(tree.insert(Product("Original", "Grocery", 250.0)));

    const std::weak_ptr<const Product> found = tree.find(Product(250.0));
    ASSERT_FALSE(found.expired());

    const std::shared_ptr<const Product> record = found.lock();
    ASSERT_TRUE(record);
    EXPECT_EQ(record->getName(), "Original");
    EXPECT_EQ(record->getCategory(), "Grocery");
    EXPECT_DOUBLE_EQ(record->getPrice(), 250.0);
}

TEST(TreeTest, FindMissingKeyReturnsEmpty) {
    const Tree tree = makeBalancedTree();

    const std::weak_ptr<const Product> found = tree.find(Product(999.0));
    EXPECT_TRUE(found.expired());
    EXPECT_FALSE(found.lock());
}

TEST(TreeTest, FindAfterRemovalReturnsEmpty) {
    Tree tree = makeBalancedTree();

    ASSERT_TRUE(tree.remove(Product(300.0)));

    EXPECT_TRUE(tree.find(Product(300.0)).expired());
    EXPECT_FALSE(tree.find(Product(200.0)).expired());
}

TEST(TreeTest, HeightEmptySingleAndMultiLevel) {
    Tree tree;
    EXPECT_EQ(tree.height(), 0u);

    tree.insert(Product("Root", "Cat", 50.0));
    EXPECT_EQ(tree.height(), 1u);

    tree.insert(Product("Left", "Cat", 30.0));
    tree.insert(Product("Right", "Cat", 70.0));
    EXPECT_EQ(tree.height(), 2u);

    tree.insert(Product("LeftLeft", "Cat", 20.0));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(TreeTest, InOrderIsAscendingAndReverseIsDescending) {
    const Tree tree = makeBalancedTree();

    EXPECT_EQ(pricesFromPrint(tree, false),
              (std::vector<double>{100.0, 200.0, 300.0, 400.0,
                                   500.0, 600.0, 700.0}));
    EXPECT_EQ(pricesFromPrint(tree, true),
              (std::vector<double>{700.0, 600.0, 500.0, 400.0,
                                   300.0, 200.0, 100.0}));
}

TEST(TreeTest, RemoveLeafKeepsBstInvariant) {
    Tree tree = makeBalancedTree();

    ASSERT_TRUE(tree.remove(Product(100.0)));

    EXPECT_EQ(tree.size(), 6u);
    EXPECT_EQ(pricesInOrder(tree),
              (std::vector<double>{200.0, 300.0, 400.0,
                                   500.0, 600.0, 700.0}));
}

TEST(TreeTest, RemoveNodeWithOneChildKeepsBstInvariant) {
    Tree tree = makeBalancedTree();
    ASSERT_TRUE(tree.insert(Product("Hotel", "Cat", 350.0)));

    ASSERT_TRUE(tree.remove(Product(300.0)));

    EXPECT_EQ(tree.size(), 7u);
    EXPECT_EQ(pricesInOrder(tree),
              (std::vector<double>{100.0, 200.0, 350.0, 400.0,
                                   500.0, 600.0, 700.0}));
    EXPECT_TRUE(tree.find(Product(300.0)).expired());
    EXPECT_FALSE(tree.find(Product(350.0)).expired());
}

TEST(TreeTest, RemoveNodeWithTwoChildrenUsesSuccessor) {
    Tree tree = makeBalancedTree();

    ASSERT_TRUE(tree.remove(Product(400.0)));

    EXPECT_EQ(tree.size(), 6u);
    EXPECT_EQ(pricesInOrder(tree),
              (std::vector<double>{100.0, 200.0, 300.0,
                                   500.0, 600.0, 700.0}));
    EXPECT_TRUE(tree.find(Product(400.0)).expired());
    EXPECT_FALSE(tree.find(Product(500.0)).expired());
}

TEST(TreeTest, RemoveMissingKeyReturnsFalseAndKeepsSize) {
    Tree tree = makeBalancedTree();
    const std::size_t oldSize = tree.size();
    const std::size_t oldHeight = tree.height();
    const std::vector<double> oldOrder = pricesInOrder(tree);

    EXPECT_FALSE(tree.remove(Product(999.0)));

    EXPECT_EQ(tree.size(), oldSize);
    EXPECT_EQ(tree.height(), oldHeight);
    EXPECT_EQ(pricesInOrder(tree), oldOrder);
}

TEST(TreeTest, MoveLeavesSourceEmpty) {
    Tree source = makeBalancedTree();
    const std::vector<double> expected = pricesInOrder(source);

    Tree moved = std::move(source);

    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.height(), 0u);

    EXPECT_EQ(moved.size(), expected.size());
    EXPECT_EQ(pricesInOrder(moved), expected);
    EXPECT_TRUE(moved.insert(Product("New", "Cat", 800.0)));
    EXPECT_EQ(moved.size(), expected.size() + 1);
}

TEST(SelectionTest, PriceCriterionSelectsInOrder) {
    const Tree tree = makeBalancedTree();

    const Selection selection = tree.select(PriceCriterion(350.0));

    ASSERT_EQ(selection.size(), 3u);
    const std::vector<double> expectedPrices{100.0, 200.0, 300.0};
    const std::vector<std::string> expectedNames{"Alpha", "Bravo", "Charlie"};

    for (std::size_t i = 0; i < selection.size(); ++i) {
        const std::shared_ptr<const Product> record = selection[i].lock();
        ASSERT_TRUE(record) << "record " << i << " is expired";
        EXPECT_DOUBLE_EQ(record->getPrice(), expectedPrices[i]);
        EXPECT_EQ(record->getName(), expectedNames[i]);
    }
}

TEST(SelectionTest, AllCriterionSelectsEveryRecord) {
    const Tree tree = makeBalancedTree();

    const Selection all = tree.select(AllCriterion{});

    ASSERT_EQ(all.size(), tree.size());
    EXPECT_EQ(pricesFromPrint(tree, false),
              (std::vector<double>{100.0, 200.0, 300.0, 400.0,
                                   500.0, 600.0, 700.0}));

    for (std::size_t i = 0; i < all.size(); ++i) {
        EXPECT_FALSE(all[i].expired());
    }
}

TEST(SelectionTest, CriterionWithoutMatchesReturnsEmpty) {
    const Tree tree = makeBalancedTree();

    const Selection selection = tree.select(PriceCriterion(50.0));

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0u);
    EXPECT_EQ(selection.capacity(), 0u);
}

TEST(SelectionTest, EmptyTreeProducesEmptySelection) {
    const Tree tree;

    const Selection selection = tree.select(AllCriterion{});

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0u);
}

TEST(SelectionTest, DifferentCriteriaGiveDifferentSelections) {
    const Tree tree = makeBalancedTree();

    const Selection below250 = tree.select(PriceCriterion(250.0));
    const Selection all = tree.select(AllCriterion{});

    EXPECT_EQ(below250.size(), 2u);
    EXPECT_EQ(all.size(), 7u);
    EXPECT_NE(below250.size(), all.size());
}

TEST(SelectionTest, SelectDoesNotModifyTree) {
    const Tree tree = makeBalancedTree();
    const std::size_t oldSize = tree.size();
    const std::size_t oldHeight = tree.height();
    const std::vector<double> oldForward = pricesFromPrint(tree, false);
    const std::vector<double> oldBackward = pricesFromPrint(tree, true);

    const Selection selection = tree.select(PriceCriterion(400.0));

    EXPECT_EQ(selection.size(), 3u);
    EXPECT_EQ(tree.size(), oldSize);
    EXPECT_EQ(tree.height(), oldHeight);
    EXPECT_EQ(pricesFromPrint(tree, false), oldForward);
    EXPECT_EQ(pricesFromPrint(tree, true), oldBackward);
}

TEST(SelectionTest, CopyIsIndependentAndDoesNotOwnRecords) {
    Tree tree = makeBalancedTree();
    Selection original = tree.select(PriceCriterion(350.0));
    ASSERT_EQ(original.size(), 3u);
    ASSERT_FALSE(original[0].expired());

    const int aliveBeforeCopy = Product::getAliveCount();
    Selection copy = original;

    EXPECT_EQ(Product::getAliveCount(), aliveBeforeCopy);
    ASSERT_EQ(copy.size(), original.size());
    ASSERT_FALSE(copy[0].expired());

    ASSERT_TRUE(tree.remove(Product(100.0)));

    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_TRUE(original[0].expired());
    EXPECT_TRUE(copy[0].expired());
    EXPECT_FALSE(original[1].expired());
    EXPECT_FALSE(copy[1].expired());
}

TEST(SelectionTest, MoveTransfersElementsAndEmptiesSource) {
    const Tree tree = makeBalancedTree();
    Selection source = tree.select(AllCriterion{});
    const std::size_t expectedSize = source.size();

    Selection moved = std::move(source);

    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.capacity(), 0u);
    EXPECT_TRUE(source.empty());

    EXPECT_EQ(moved.size(), expectedSize);
    EXPECT_EQ(moved.size(), tree.size());
    ASSERT_FALSE(moved[0].expired());
}

TEST(SelectionTest, RemovingSelectedRecordKeepsSizeAndExpiresReference) {
    Tree tree = makeBalancedTree();
    Selection selection = tree.select(PriceCriterion(250.0));
    ASSERT_EQ(selection.size(), 2u);
    ASSERT_FALSE(selection[0].expired());

    ASSERT_TRUE(tree.remove(Product(100.0)));

    EXPECT_EQ(selection.size(), 2u);
    EXPECT_TRUE(selection[0].expired());
    EXPECT_FALSE(selection[0].lock());
    EXPECT_FALSE(selection[1].expired());
}

TEST(SelectionTest, IndexOutOfRangeThrows) {
    const Tree tree = makeBalancedTree();
    const Selection selection = tree.select(AllCriterion{});
    const Selection empty;

    EXPECT_THROW(selection[selection.size()], std::out_of_range);
    EXPECT_THROW(selection[1000], std::out_of_range);
    EXPECT_THROW(empty[0], std::out_of_range);
}

TEST(AliveCounterTest, TreeDestructionReleasesAllRecords) {
    const int baseline = Product::getAliveCount();

    {
        Tree tree = makeBalancedTree();
        EXPECT_EQ(tree.size(), 7u);
        EXPECT_EQ(Product::getAliveCount(), baseline + 7);
    }

    EXPECT_EQ(Product::getAliveCount(), baseline);
}

TEST(AliveCounterTest, SuccessfulRemovalDecreasesCountByOne) {
    Tree tree = makeBalancedTree();
    const int before = Product::getAliveCount();

    ASSERT_TRUE(tree.remove(Product(400.0)));

    EXPECT_EQ(Product::getAliveCount(), before - 1);
}
