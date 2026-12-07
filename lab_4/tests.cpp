#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>

#include "deposit.h"
#include "credit.h"
#include "card.h"
#include "bank_product_collection.h"

TEST(DepositTest, Metric) {
    Deposit deposit(100000, 10, 2, false);
    EXPECT_DOUBLE_EQ(deposit.metric(), 10000);
    EXPECT_DOUBLE_EQ(deposit.GetSum(), 100000);
    EXPECT_DOUBLE_EQ(deposit.GetRate(), 10);
    EXPECT_DOUBLE_EQ(deposit.GetYears(), 2);
    EXPECT_NEAR(Deposit(100000, 10, 2, true).metric(), 10500, 1e-8);
}

TEST(CreditTest, Metric) {
    EXPECT_DOUBLE_EQ(Credit(100000, 10, 2, false).metric(), 10000);
    // Один платёж: 1200 основного долга + 12 процентов, метрика = 12 платежей.
    EXPECT_NEAR(Credit(1200, 12, 1.0 / 12.0, true).metric(), 14544, 1e-7);
    EXPECT_DOUBLE_EQ(Credit(120000, 0, 2, true).metric(), 60000);
}

TEST(CardTest, Metric) {
    EXPECT_DOUBLE_EQ(Card(50000, 2).metric(), 1000);
    EXPECT_DOUBLE_EQ(Card(120000, 1.5).metric(), 1800);
}

TEST(ProductsTest, SpecificMethods) {
    EXPECT_TRUE(Deposit(100, 10, 1, true).isCumulative());
    EXPECT_FALSE(Deposit(100, 10, 1, false).isCumulative());
    EXPECT_TRUE(Credit(100, 10, 1, true).isAnnuity());
    EXPECT_FALSE(Credit(100, 10, 1, false).isAnnuity());
    EXPECT_TRUE(Card(0, 2).hasCashback());
    EXPECT_FALSE(Card(100, 0).hasCashback());
}

TEST(ProductsTest, DynamicCast) {
    Deposit deposit;
    Credit credit;
    Card card;
    BankProduct* products[] = {&deposit, &credit, &card};
    EXPECT_EQ(dynamic_cast<Deposit*>(products[0]), &deposit);
    EXPECT_EQ(dynamic_cast<Credit*>(products[1]), &credit);
    EXPECT_EQ(dynamic_cast<Card*>(products[2]), &card);
    EXPECT_EQ(dynamic_cast<Card*>(products[0]), nullptr);
    EXPECT_EQ(dynamic_cast<Deposit*>(products[1]), nullptr);
    EXPECT_EQ(dynamic_cast<Credit*>(products[2]), nullptr);
}

TEST(ProductsTest, OutputContainsTypeAndFields) {
    std::ostringstream out;
    out << Deposit(1000, 10, 2, true) << '\n'
        << Credit(2000, 12, 3, false) << '\n'
        << Card(50000, 2);
    EXPECT_EQ(out.str(), "Deposit 1000 10 2 1\nCredit 2000 12 3 0\nCard 50000 2");
}

TEST(ProductsTest, InputThroughBaseReferences) {
    Deposit deposit;
    Credit credit;
    Card card;
    BankProduct& d = deposit;
    BankProduct& c = credit;
    BankProduct& k = card;
    std::istringstream in("Deposit 100000 10 2 1 Credit 120000 0 2 1 Card 50000 2");
    in >> d >> c >> k;
    EXPECT_FALSE(in.fail());
    EXPECT_NEAR(deposit.metric(), 10500, 1e-8);
    EXPECT_DOUBLE_EQ(credit.metric(), 60000);
    EXPECT_DOUBLE_EQ(card.metric(), 1000);
}

TEST(ProductsTest, InvalidInputPreservesObjects) {
    Deposit deposit(1000, 10, 2, true);
    Credit credit(2000, 12, 3, true);
    Card card(50000, 2);
    std::istringstream bad_deposit("Deposit 50 10 0 1");
    std::istringstream bad_credit("Credit -5 10 1 1");
    std::istringstream bad_card("Card 100 101");
    EXPECT_THROW(bad_deposit >> deposit, std::invalid_argument);
    EXPECT_THROW(bad_credit >> credit, std::invalid_argument);
    EXPECT_THROW(bad_card >> card, std::invalid_argument);
    EXPECT_DOUBLE_EQ(deposit.GetSum(), 1000);
    EXPECT_DOUBLE_EQ(deposit.GetYears(), 2);
    EXPECT_DOUBLE_EQ(credit.GetSum(), 2000);
    EXPECT_DOUBLE_EQ(card.GetSpending(), 50000);
    EXPECT_DOUBLE_EQ(card.GetRate(), 2);
}

TEST(ProductsTest, EqualityAndConversion) {
    {
        Deposit deposit(1000, 10, 1, false);
        Card equal(5000, 2), different(5000, 3);
        EXPECT_TRUE(deposit == equal);
        EXPECT_FALSE(deposit != equal);
        EXPECT_FALSE(deposit == different);
        EXPECT_TRUE(deposit != different);
        Card zero, near(BANK_PRODUCT_EPS / 2, 100), far(BANK_PRODUCT_EPS * 2, 100);
        EXPECT_TRUE(zero == near);
        EXPECT_FALSE(zero == far);
    }
    {
        Deposit deposit(1000, 10, 1, false);
        Credit credit(120000, 0, 2, true);
        Card card(50000, 2);
        EXPECT_DOUBLE_EQ(static_cast<double>(deposit), 100);
        EXPECT_DOUBLE_EQ(static_cast<double>(credit), 60000);
        EXPECT_DOUBLE_EQ(static_cast<double>(card), 1000);
    }
}

TEST(ProductsTest, BoundaryValues) {
    EXPECT_THROW(Deposit(-1, 10, 1, false), std::invalid_argument);
    EXPECT_THROW(Deposit(1, -10, 1, false), std::invalid_argument);
    EXPECT_THROW(Deposit(1, 10, 0, false), std::invalid_argument);
    EXPECT_THROW(Deposit(1, 10, -1, false), std::invalid_argument);
    EXPECT_THROW(Credit(-1, 10, 1, false), std::invalid_argument);
    EXPECT_THROW(Credit(1, -10, 1, false), std::invalid_argument);
    EXPECT_THROW(Credit(1, 10, 0, false), std::invalid_argument);
    EXPECT_THROW(Credit(1, 10, -1, false), std::invalid_argument);
    EXPECT_THROW(Card(-1, 2), std::invalid_argument);
    EXPECT_THROW(Card(1, -2), std::invalid_argument);
    EXPECT_THROW(Card(1, 101), std::invalid_argument);
    EXPECT_DOUBLE_EQ(Deposit(0, 10, 2, true).metric(), 0);
    EXPECT_DOUBLE_EQ(Deposit(1000, 0, 2, true).metric(), 0);
    EXPECT_DOUBLE_EQ(Credit(0, 10, 2, true).metric(), 0);
    EXPECT_DOUBLE_EQ(Credit(1000, 0, 2, false).metric(), 0);
    EXPECT_DOUBLE_EQ(Card(0, 2).metric(), 0);
    EXPECT_DOUBLE_EQ(Card(1000, 0).metric(), 0);
}

TEST(CollectionTest, EmptyCollection) {
    BankProductCollection collection;
    EXPECT_TRUE(collection.empty());
    EXPECT_EQ(collection.size(), 0u);
    EXPECT_DOUBLE_EQ(collection.totalMetric(), 0);
    EXPECT_THROW(collection.at(0), std::out_of_range);
    EXPECT_THROW(collection.remove(0), std::out_of_range);
    EXPECT_NO_THROW(collection.clear());
}

TEST(CollectionTest, MixedProductsAndTotal) {
    BankProductCollection collection;
    collection.add(new Deposit(1000, 10, 1, false));
    collection.add(new Credit(1000, 10, 1, false));
    collection.add(new Card(1000, 2));
    const BankProductCollection& view = collection;
    EXPECT_EQ(view.size(), 3u);
    EXPECT_DOUBLE_EQ(view.totalMetric(), 220);
    EXPECT_NE(dynamic_cast<const Deposit*>(&view.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<const Credit*>(&view.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<const Card*>(&view.at(2)), nullptr);
    EXPECT_THROW(collection.add(nullptr), std::invalid_argument);
    EXPECT_THROW(collection.add(&collection.at(0)), std::invalid_argument);
    collection.remove(1);
    EXPECT_EQ(collection.size(), 2u);
    EXPECT_DOUBLE_EQ(collection.totalMetric(), 120);
    EXPECT_THROW(collection.remove(2), std::out_of_range);
}

TEST(CollectionTest, DeepCopy) {
    BankProductCollection source;
    source.add(new Deposit(1000, 10, 1, false));
    source.add(new Credit(1000, 10, 1, false));
    source.add(new Card(1000, 2));
    BankProductCollection copy(source);
    for (std::size_t i = 0; i < source.size(); ++i) {
        EXPECT_NE(&source.at(i), &copy.at(i));
    }
    EXPECT_NE(dynamic_cast<Deposit*>(&copy.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<Credit*>(&copy.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<Card*>(&copy.at(2)), nullptr);
    std::istringstream in("Card 2000 2");
    in >> copy.at(2);
    EXPECT_DOUBLE_EQ(source.totalMetric(), 220);
    EXPECT_DOUBLE_EQ(copy.totalMetric(), 240);
    BankProductCollection assigned;
    assigned.add(new Card());
    assigned = source;
    EXPECT_NE(&assigned.at(0), &source.at(0));
    EXPECT_DOUBLE_EQ(assigned.totalMetric(), 220);
}

TEST(CollectionTest, MoveConstructorAndAssignment) {
    BankProductCollection source;
    source.add(new Card(1000, 2));
    BankProduct* address = &source.at(0);
    BankProductCollection moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(&moved.at(0), address);
    BankProductCollection target;
    target.add(new Deposit());
    target = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(&target.at(0), address);
    BankProductCollection* self = &target;
    target = std::move(*self);
    EXPECT_EQ(&target.at(0), address);
    source.add(new Card());
    EXPECT_EQ(source.size(), 1u);
}

namespace {
class TrackedProduct : public BankProduct {
    public:
        static inline int alive = 0;
        TrackedProduct() { ++alive; }
        ~TrackedProduct() override { --alive; }
        double metric() const override { return 1; }
        void print(std::ostream&) const override {}
        void read(std::istream&) override {}
        TrackedProduct* clone() const override { return new TrackedProduct(); }
};
}

TEST(CollectionTest, VirtualDestructionAndClear) {
    ASSERT_EQ(TrackedProduct::alive, 0);
    BankProduct* product = new TrackedProduct();
    delete product;
    EXPECT_EQ(TrackedProduct::alive, 0);
    {
        BankProductCollection collection;
        collection.add(new TrackedProduct());
        collection.add(new TrackedProduct());
        collection.remove(0);
        EXPECT_EQ(TrackedProduct::alive, 1);
        collection.clear();
        collection.clear();
        EXPECT_EQ(TrackedProduct::alive, 0);
        collection.add(new TrackedProduct());
    }
    EXPECT_EQ(TrackedProduct::alive, 0);
}

