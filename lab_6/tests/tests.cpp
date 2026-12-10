#include <gtest/gtest.h>

#include <chrono>
#include <limits>
#include <memory>
#include <new>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "adapter/interface.h"
#include "models/quarterly_abonement.h"

namespace {

class CinemaTest : public testing::Test {
    protected:
        MemoryRepository repository_;
        CommandService commands_{repository_};
        QueryService queries_{repository_};
        MonthlyFactory monthly_;
        AnnualFactory annual_;
        DateTime date_ = parse_date("2026-12-09 12:00");

        void add_session(int day = 1) {
            auto start = this->date_ + std::chrono::days(day);
            this->commands_.add_session("Фильм", start, start + std::chrono::hours(2));
        }

        void add_monthly(double price = 1000) {
            this->commands_.add_abonement(this->monthly_, "Иван Иванов", price, this->date_);
        }
};

class RejectVisitRepository final : public CinemaRepository {
    private:
        MemoryRepository repository_;

    public:
        const Session& session(int id) const override { return this->repository_.session(id); }
        const Abonement& abonement(int id) const override { return this->repository_.abonement(id); }
        const Visit& visit(int id) const override { return this->repository_.visit(id); }
        std::vector<const Session*> sessions() const override { return this->repository_.sessions(); }
        std::vector<const Abonement*> abonements() const override { return this->repository_.abonements(); }
        std::vector<const Visit*> visits() const override { return this->repository_.visits(); }
        int next_session_id() const override { return this->repository_.next_session_id(); }
        int next_abonement_id() const override { return this->repository_.next_abonement_id(); }
        int next_visit_id() const override { return this->repository_.next_visit_id(); }
        Abonement& mutable_abonement(int id) override { return this->repository_.mutable_abonement(id); }
        void add_session(Session value) override { this->repository_.add_session(std::move(value)); }
        void add_abonement(std::unique_ptr<Abonement> value) override {
            this->repository_.add_abonement(std::move(value));
        }
        void add_visit(Visit) override { throw std::bad_alloc(); }
        void update_session(Session value) override { this->repository_.update_session(std::move(value)); }
        void update_visit(Visit value) override { this->repository_.update_visit(value); }
        void erase_session(int id) override { this->repository_.erase_session(id); }
        void erase_abonement(int id) override { this->repository_.erase_abonement(id); }
        void erase_visit(int id) override { this->repository_.erase_visit(id); }
};

class UnvisitedCriterion final : public AbonementCriterion {
    public:
        bool matches(const Abonement&, std::size_t visits) const override { return visits == 0; }
};

class UnvisitedFactory final : public CriterionFactory {
    public:
        std::string_view name() const override { return "Без посещений"; }
        std::string_view prompt() const override { return "Нажмите Enter: "; }
        std::unique_ptr<AbonementCriterion> create(const std::string&) const override {
            return std::make_unique<UnvisitedCriterion>();
        }
};

}

TEST(DateTest, CalendarAndInputValidation) {
    EXPECT_EQ(format_date(parse_date("2028-02-29 23:59")), "2028-02-29 23:59");
    EXPECT_THROW(parse_date("2026-02-29 12:00"), std::invalid_argument);
    EXPECT_THROW(parse_date("2026-04-31 12:00"), std::invalid_argument);
    EXPECT_THROW(parse_date("2026-12-09 24:00"), std::invalid_argument);
    EXPECT_THROW(parse_date("2026-12-09 12:60"), std::invalid_argument);
    EXPECT_THROW(parse_date("2026-1x-09 12:00"), std::invalid_argument);
    EXPECT_THROW(parse_date("2026-12-09 12:00x"), std::invalid_argument);
    EXPECT_THROW(parse_date("1800-01-01 00:00"), std::invalid_argument);
    EXPECT_EQ(parse_integer(" 12 "), 12);
    EXPECT_THROW(parse_integer("2x"), std::invalid_argument);
    EXPECT_THROW(parse_integer("999999999999999999999"), std::invalid_argument);
    EXPECT_THROW(parse_number("12.5x"), std::invalid_argument);
}

TEST_F(CinemaTest, ModelsRejectInvalidParameters) {
    EXPECT_THROW(Session(0, "Фильм", this->date_, this->date_ + std::chrono::hours(1)), std::invalid_argument);
    EXPECT_THROW(Session(1, " ", this->date_, this->date_ + std::chrono::hours(1)), std::invalid_argument);
    EXPECT_THROW(Session(1, "Фильм", this->date_, this->date_), std::invalid_argument);
    EXPECT_THROW(Session(1, "Фильм", this->date_, this->date_ - std::chrono::hours(1)), std::invalid_argument);
    EXPECT_THROW(Visit(1, 0, 1), std::invalid_argument);
    EXPECT_THROW(MonthlyAbonement(1, " ", 100, this->date_), std::invalid_argument);
    EXPECT_THROW(AnnualAbonement(1, "Иван", -1, this->date_), std::invalid_argument);
    EXPECT_THROW(AnnualAbonement(1, "Иван", std::numeric_limits<double>::quiet_NaN(), this->date_), std::invalid_argument);
    EXPECT_THROW(PriceCriterion{std::numeric_limits<double>::infinity()}, std::invalid_argument);
}

TEST_F(CinemaTest, PolymorphicValidityAndInclusiveExpiry) {
    auto monthly = this->monthly_.create(1, "Иван", 1000, this->date_);
    auto annual = this->annual_.create(2, "Анна", 8000, this->date_);
    EXPECT_EQ(monthly->GetEnd(), this->date_ + std::chrono::days(30));
    EXPECT_EQ(annual->GetEnd(), this->date_ + std::chrono::days(365));
    EXPECT_FALSE(monthly->is_valid(this->date_ - std::chrono::seconds(1)));
    EXPECT_TRUE(monthly->is_valid(monthly->GetEnd()));
    EXPECT_FALSE(monthly->is_valid(monthly->GetEnd() + std::chrono::seconds(1)));
    EXPECT_TRUE(annual->is_valid(annual->GetEnd()));
    EXPECT_FALSE(annual->is_valid(annual->GetEnd() + std::chrono::seconds(1)));
    for (int i = 0; i < 10; ++i) { monthly->register_visit(); }
    EXPECT_FALSE(monthly->is_valid(this->date_));
    for (int i = 0; i < 50; ++i) { annual->register_visit(); }
    EXPECT_TRUE(annual->is_valid(this->date_));
    EXPECT_FALSE(annual->GetRemaining().has_value());
    monthly->cancel_visit();
    EXPECT_EQ(monthly->GetRemaining(), 1u);
    EXPECT_TRUE(monthly->is_valid(this->date_));
}

TEST_F(CinemaTest, SessionCrudAndStableIds) {
    this->add_session();
    EXPECT_EQ(this->queries_.find_session(1).GetFilm(), "Фильм");
    this->commands_.edit_session(1, "Новый", this->date_, this->date_ + std::chrono::hours(1));
    EXPECT_EQ(this->queries_.find_session(1).GetFilm(), "Новый");
    EXPECT_THROW(this->commands_.edit_session(1, "Ошибка", this->date_, this->date_), std::invalid_argument);
    EXPECT_EQ(this->queries_.find_session(1).GetFilm(), "Новый");
    this->commands_.remove_session(1);
    EXPECT_THROW(this->queries_.find_session(1), std::out_of_range);
    this->add_session();
    EXPECT_EQ(this->queries_.sessions().at(0)->GetId(), 2);
    EXPECT_THROW(this->commands_.remove_session(100), std::out_of_range);
}

TEST_F(CinemaTest, AbonementCrudPreservesTypeTermAndBalance) {
    this->add_monthly();
    this->add_session();
    this->commands_.register_visit(1, 1);
    this->commands_.edit_abonement(1, "Новое имя", 500);
    const auto& pass = this->queries_.find_abonement(1);
    EXPECT_EQ(pass.GetOwner(), "Новое имя");
    EXPECT_DOUBLE_EQ(pass.GetPrice(), 500);
    EXPECT_EQ(pass.GetRemaining(), 9u);
    EXPECT_EQ(pass.GetEnd(), this->date_ + std::chrono::days(30));
    EXPECT_EQ(pass.GetType(), "Месячный");
    EXPECT_THROW(this->commands_.edit_abonement(1, "Плохое изменение", -1), std::invalid_argument);
    EXPECT_EQ(pass.GetOwner(), "Новое имя");
    EXPECT_DOUBLE_EQ(pass.GetPrice(), 500);
    this->commands_.remove_visit(1);
    this->commands_.remove_abonement(1);
    EXPECT_TRUE(this->queries_.abonements().empty());
    this->add_monthly();
    EXPECT_EQ(this->queries_.find_abonement(2).GetRemaining(), 10u);
}

TEST_F(CinemaTest, RegisterAndCancelVisitKeepTablesConsistent) {
    this->add_monthly();
    this->add_session();
    this->commands_.register_visit(1, 1);
    EXPECT_EQ(this->queries_.find_visit(1).GetAbonementId(), 1);
    EXPECT_EQ(this->queries_.find_visit(1).GetSessionId(), 1);
    EXPECT_EQ(this->queries_.visit_count(1), 1u);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 9u);
    EXPECT_THROW(this->commands_.register_visit(1, 1), std::invalid_argument);
    EXPECT_EQ(this->queries_.visit_count(1), 1u);
    this->commands_.remove_visit(1);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 10u);
    EXPECT_EQ(this->queries_.visit_count(1), 0u);
    EXPECT_THROW(this->commands_.remove_visit(1), std::out_of_range);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 10u);
    this->commands_.register_visit(1, 1);
    EXPECT_EQ(this->queries_.find_visit(2).GetId(), 2);
}

TEST_F(CinemaTest, ExpiryUsesStartEvenWhenSessionEndsLater) {
    this->add_monthly();
    auto end = this->queries_.find_abonement(1).GetEnd();
    this->commands_.add_session("Граница", end, end + std::chrono::hours(2));
    this->commands_.register_visit(1, 1);
    this->commands_.add_session("Позже", end + std::chrono::seconds(1), end + std::chrono::hours(2));
    EXPECT_THROW(this->commands_.register_visit(1, 2), std::invalid_argument);
    this->commands_.add_session("Раньше", this->date_ - std::chrono::days(1), this->date_);
    EXPECT_THROW(this->commands_.register_visit(1, 3), std::invalid_argument);
    EXPECT_EQ(this->queries_.visit_count(1), 1u);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 9u);
}

TEST_F(CinemaTest, LimitAndMissingReferencesDoNotSpendVisits) {
    this->add_monthly();
    for (int i = 0; i < 11; ++i) { this->add_session(); }
    EXPECT_THROW(this->commands_.register_visit(1, 100), std::out_of_range);
    EXPECT_THROW(this->commands_.register_visit(100, 1), std::out_of_range);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 10u);
    for (int i = 1; i <= 10; ++i) { this->commands_.register_visit(1, i); }
    EXPECT_THROW(this->commands_.register_visit(1, 11), std::invalid_argument);
    EXPECT_EQ(this->queries_.visit_count(1), 10u);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 0u);
}

TEST_F(CinemaTest, RepositoryFailureDoesNotSpendVisit) {
    RejectVisitRepository repository;
    CommandService commands(repository);
    commands.add_abonement(this->monthly_, "Иван", 100, this->date_);
    commands.add_session("Фильм", this->date_, this->date_ + std::chrono::hours(1));
    EXPECT_THROW(commands.register_visit(1, 1), std::bad_alloc);
    EXPECT_EQ(repository.abonement(1).GetRemaining(), 10u);
    EXPECT_TRUE(repository.visits().empty());
    EXPECT_EQ(repository.next_visit_id(), 1);
}

TEST_F(CinemaTest, VisitTransferWorksWithExhaustedAbonement) {
    this->add_monthly();
    for (int i = 0; i < 11; ++i) { this->add_session(); }
    for (int i = 1; i <= 10; ++i) { this->commands_.register_visit(1, i); }
    this->commands_.edit_visit(1, 11);
    EXPECT_EQ(this->queries_.find_visit(1).GetSessionId(), 11);
    EXPECT_EQ(this->queries_.visit_count(1), 10u);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 0u);
    EXPECT_THROW(this->commands_.edit_visit(1, 2), std::invalid_argument);
    this->add_session(31);
    EXPECT_THROW(this->commands_.edit_visit(1, 12), std::invalid_argument);
    EXPECT_EQ(this->queries_.find_visit(1).GetSessionId(), 11);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 0u);
}

TEST_F(CinemaTest, RelatedRecordsCannotBeDeletedOrSessionChanged) {
    this->add_monthly();
    this->add_session();
    this->commands_.register_visit(1, 1);
    EXPECT_THROW(this->commands_.remove_session(1), std::invalid_argument);
    EXPECT_THROW(this->commands_.remove_abonement(1), std::invalid_argument);
    EXPECT_THROW(this->commands_.edit_session(1, "Другое", this->date_, this->date_ + std::chrono::hours(1)), std::invalid_argument);
    EXPECT_EQ(this->queries_.find_session(1).GetFilm(), "Фильм");
    EXPECT_EQ(this->queries_.visits().size(), 1u);
    this->commands_.remove_visit(1);
    this->commands_.remove_session(1);
    this->commands_.remove_abonement(1);
    EXPECT_TRUE(this->queries_.sessions().empty());
    EXPECT_TRUE(this->queries_.abonements().empty());
}

TEST_F(CinemaTest, CriteriaAndCountsAreQueries) {
    this->add_monthly(1000);
    this->commands_.add_abonement(this->annual_, "Анна", 8000, this->date_);
    this->add_session();
    this->commands_.register_visit(1, 1);
    EXPECT_EQ(this->queries_.count(VisitsCriterion(1)), 1u);
    auto by_price = this->queries_.select(PriceCriterion(1000));
    ASSERT_EQ(by_price.size(), 1u);
    EXPECT_EQ(by_price[0].abonement->GetId(), 1);
    EXPECT_EQ(this->queries_.count(PriceCriterion(999)), 0u);
    EXPECT_EQ(this->queries_.count(ActiveCriterion(this->date_ + std::chrono::days(30))), 2u);
    EXPECT_EQ(this->queries_.count(ActiveCriterion(this->date_ + std::chrono::days(31))), 1u);
    EXPECT_EQ(this->queries_.count(ActiveCriterion(this->date_ - std::chrono::seconds(1))), 0u);
    EXPECT_EQ(this->queries_.find_abonement(1).GetRemaining(), 9u);
    EXPECT_EQ(this->queries_.visits().size(), 1u);
    EXPECT_EQ(this->queries_.abonements().size(), 2u);
}

TEST_F(CinemaTest, TopUsesVisitCountAndIdForTies) {
    this->add_monthly();
    this->add_monthly();
    this->add_monthly();
    this->add_session();
    this->add_session();
    this->commands_.register_visit(2, 1);
    this->commands_.register_visit(2, 2);
    this->commands_.register_visit(1, 1);
    this->commands_.register_visit(3, 1);
    auto top = this->queries_.top(2);
    ASSERT_EQ(top.size(), 2u);
    EXPECT_EQ(top[0].abonement->GetId(), 2);
    EXPECT_EQ(top[1].abonement->GetId(), 1);
    EXPECT_EQ(this->queries_.top(20).size(), 3u);
    EXPECT_THROW(this->queries_.top(0), std::invalid_argument);
    auto all = this->queries_.abonements();
    EXPECT_EQ(all[0].abonement->GetId(), 1);
    EXPECT_EQ(all[1].abonement->GetId(), 2);
}

TEST_F(CinemaTest, ConditionalDeleteValidatesWholeSelectionFirst) {
    this->add_monthly(100);
    this->add_monthly(200);
    this->add_monthly(300);
    this->add_session();
    this->commands_.register_visit(2, 1);
    EXPECT_THROW(this->commands_.remove_abonements(PriceCriterion(200)), std::invalid_argument);
    EXPECT_EQ(this->queries_.abonements().size(), 3u);
    EXPECT_NO_THROW(this->queries_.find_abonement(1));
    this->commands_.remove_abonements(PriceCriterion(100));
    EXPECT_EQ(this->queries_.abonements().size(), 2u);
    EXPECT_THROW(this->queries_.find_abonement(1), std::out_of_range);
    EXPECT_NO_THROW(this->queries_.find_abonement(2));
    EXPECT_NO_THROW(this->commands_.remove_abonements(PriceCriterion(0)));
}

TEST_F(CinemaTest, EmptyRepositoryAndFactories) {
    EXPECT_TRUE(this->queries_.select(VisitsCriterion(0)).empty());
    EXPECT_EQ(this->queries_.count(PriceCriterion(100)), 0u);
    EXPECT_TRUE(this->queries_.top(5).empty());
    EXPECT_NO_THROW(this->commands_.remove_abonements(VisitsCriterion(0)));
    EXPECT_THROW(this->queries_.find_visit(1), std::out_of_range);
    EXPECT_THROW(this->queries_.visit_count(1), std::out_of_range);
    VisitsFactory visits;
    PriceFactory price;
    ActiveFactory active;
    EXPECT_THROW(visits.create("-1"), std::invalid_argument);
    EXPECT_THROW(visits.create("2.5"), std::invalid_argument);
    EXPECT_THROW(price.create("-1"), std::invalid_argument);
    EXPECT_THROW(active.create("ошибка"), std::invalid_argument);
    EXPECT_THROW(this->repository_.add_abonement(nullptr), std::invalid_argument);
}

TEST_F(CinemaTest, ExtensionsWorkThroughExistingServicesAndMenu) {
    AbonementFactories abonements;
    abonements.push_back(std::make_unique<QuarterlyFactory>());
    CriterionFactories criteria;
    criteria.push_back(std::make_unique<UnvisitedFactory>());
    std::istringstream input("2\n1\nТестовый владелец\n3000\n16\n1\n\n0\n");
    std::ostringstream output;
    ConsoleInterface interface(this->commands_, this->queries_, abonements, criteria, input, output);
    interface.run();
    ASSERT_EQ(this->queries_.abonements().size(), 1u);
    const Abonement& pass = this->queries_.find_abonement(1);
    EXPECT_EQ(pass.GetType(), "Квартальный");
    EXPECT_EQ(pass.GetEnd() - pass.GetRegistered(), std::chrono::days(90));
    EXPECT_EQ(pass.GetRemaining(), 30u);
    EXPECT_TRUE(pass.is_valid(pass.GetRegistered() + std::chrono::days(40)));
    EXPECT_NE(output.str().find("Квартальный"), std::string::npos);
    EXPECT_NE(output.str().find("Без посещений"), std::string::npos);
    EXPECT_EQ(this->queries_.count(UnvisitedCriterion()), 1u);
    this->commands_.add_session("Фильм", pass.GetRegistered(), pass.GetRegistered() + std::chrono::hours(1));
    this->commands_.register_visit(1, 1);
    EXPECT_EQ(pass.GetRemaining(), 29u);
    EXPECT_EQ(this->queries_.count(UnvisitedCriterion()), 0u);
}

TEST_F(CinemaTest, ConsoleBadInputAndEofPreserveRecords) {
    this->add_monthly();
    AbonementFactories abonements;
    abonements.push_back(std::make_unique<MonthlyFactory>());
    CriterionFactories criteria;
    criteria.push_back(std::make_unique<VisitsFactory>());
    for (const std::string text : {"11\n1\nНовое имя\n-1\n0\n", "11\n1\nНовое имя\n",
                                    "11\n1\nНовое имя\n12oops\n0\n"}) {
        std::istringstream input(text);
        std::ostringstream output;
        ConsoleInterface interface(this->commands_, this->queries_, abonements, criteria, input, output);
        interface.run();
        EXPECT_EQ(this->queries_.find_abonement(1).GetOwner(), "Иван Иванов");
        EXPECT_DOUBLE_EQ(this->queries_.find_abonement(1).GetPrice(), 1000);
    }
    std::istringstream input("13\n15\n3\n10\n12\n7\n9\n0\n");
    std::ostringstream output;
    ConsoleInterface interface(this->commands_, this->queries_, abonements, criteria, input, output);
    interface.run();
    EXPECT_EQ(output.str().find("от 1 до 0"), std::string::npos);
    EXPECT_EQ(output.str().find("Номер (от 1 до"), std::string::npos);
    EXPECT_TRUE(this->queries_.sessions().empty());
}

TEST_F(CinemaTest, AnnualVisitsAndCloneDoNotIntroduceLimit) {
    this->commands_.add_abonement(this->annual_, "Анна", 8000, this->date_);
    for (int i = 0; i < 12; ++i) {
        this->add_session(100);
        this->commands_.register_visit(1, i + 1);
    }
    EXPECT_EQ(this->queries_.visit_count(1), 12u);
    EXPECT_EQ(this->queries_.count(VisitsCriterion(11)), 1u);
    this->commands_.remove_visit(1);
    EXPECT_FALSE(this->queries_.find_abonement(1).GetRemaining());
    this->commands_.edit_visit(2, 1);
    EXPECT_EQ(this->queries_.visit_count(1), 11u);
    auto clone = this->queries_.find_abonement(1).clone();
    clone->edit("Копия", 1);
    EXPECT_EQ(this->queries_.find_abonement(1).GetOwner(), "Анна");
    EXPECT_TRUE(std::has_virtual_destructor_v<Abonement>);
    EXPECT_TRUE(std::has_virtual_destructor_v<CinemaRepository>);
    EXPECT_TRUE(std::has_virtual_destructor_v<AbonementCriterion>);
}
