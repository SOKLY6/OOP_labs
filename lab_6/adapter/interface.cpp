#include "adapter/interface.h"

#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <utility>

ConsoleInterface::ConsoleInterface(CommandService& commands, const QueryService& queries,
                                   const AbonementFactories& abonement_factories,
                                   const CriterionFactories& criterion_factories,
                                   std::istream& input, std::ostream& output)
    : commands_(commands), queries_(queries), abonement_factories_(abonement_factories),
      criterion_factories_(criterion_factories), input_(input), output_(output) {}

std::string ConsoleInterface::input_line(std::string_view prompt) {
    this->output_ << prompt;
    std::string line;
    if (not std::getline(this->input_, line)) {
        throw std::invalid_argument("Ввод завершён");
    }
    return line;
}

int ConsoleInterface::input_id(std::string_view prompt) {
    int id = parse_integer(this->input_line(prompt));
    if (id <= 0) { throw std::invalid_argument("ID должен быть положительным"); }
    return id;
}

std::size_t ConsoleInterface::input_index(std::size_t size) {
    if (size == 0) { throw std::invalid_argument("Список пуст"); }
    this->output_ << "Номер (от 1 до " << size << "): ";
    int number = parse_integer(this->input_line(""));
    if (number <= 0 or static_cast<std::size_t>(number) > size) {
        throw std::out_of_range("Нет элемента с таким номером");
    }
    return static_cast<std::size_t>(number - 1);
}

std::unique_ptr<AbonementCriterion> ConsoleInterface::input_criterion() {
    for (std::size_t i = 0; i < this->criterion_factories_.size(); ++i) {
        this->output_ << i + 1 << ". " << this->criterion_factories_[i]->name() << '\n';
    }
    const auto& factory = *this->criterion_factories_.at(this->input_index(this->criterion_factories_.size()));
    return factory.create(this->input_line(factory.prompt()));
}

void ConsoleInterface::print_session(const Session& session) {
    this->output_ << "ID " << session.GetId() << " | " << session.GetFilm()
                  << " | " << format_date(session.GetStart()) << " — " << format_date(session.GetEnd()) << '\n';
}

void ConsoleInterface::print_abonement(const Abonement& abonement, std::size_t visits) {
    this->output_ << "ID " << abonement.GetId() << " | " << abonement.GetType()
                  << " | " << abonement.GetOwner() << " | Цена: " << abonement.GetPrice()
                  << " | С " << format_date(abonement.GetRegistered())
                  << " по " << format_date(abonement.GetEnd())
                  << " | Посещений: " << visits << " | Осталось: ";
    if (auto remaining = abonement.GetRemaining()) { this->output_ << *remaining; }
    else { this->output_ << "без лимита"; }
    this->output_ << '\n';
}

void ConsoleInterface::print_visit(const Visit& visit) {
    this->output_ << "ID " << visit.GetId() << " | Абонемент " << visit.GetAbonementId()
                  << " | Сеанс " << visit.GetSessionId() << '\n';
}

void ConsoleInterface::print_abonements(const std::vector<AbonementResult>& rows) {
    if (rows.empty()) { this->output_ << "Список абонементов пуст.\n"; }
    for (std::size_t i = 0; i < rows.size(); ++i) {
        this->output_ << i + 1 << ". ";
        this->print_abonement(*rows[i].abonement, rows[i].visits);
    }
}

int ConsoleInterface::choose_session() {
    auto rows = this->queries_.sessions();
    if (rows.empty()) { throw std::invalid_argument("Список сеансов пуст"); }
    for (std::size_t i = 0; i < rows.size(); ++i) {
        this->output_ << i + 1 << ". ";
        this->print_session(*rows[i]);
    }
    return rows[this->input_index(rows.size())]->GetId();
}

int ConsoleInterface::choose_abonement() {
    auto rows = this->queries_.abonements();
    if (rows.empty()) { throw std::invalid_argument("Список абонементов пуст"); }
    this->print_abonements(rows);
    return rows[this->input_index(rows.size())].abonement->GetId();
}

int ConsoleInterface::choose_visit() {
    auto rows = this->queries_.visits();
    if (rows.empty()) { throw std::invalid_argument("Список посещений пуст"); }
    for (std::size_t i = 0; i < rows.size(); ++i) {
        this->output_ << i + 1 << ". ";
        this->print_visit(*rows[i]);
    }
    return rows[this->input_index(rows.size())]->GetId();
}

void ConsoleInterface::menu() {
    this->output_ << "\n1. Добавить сеанс\n"
                  << "2. Оформить абонемент\n"
                  << "3. Зарегистрировать посещение\n"
                  << "4. Показать сеансы\n"
                  << "5. Показать абонементы\n"
                  << "6. Показать посещения\n"
                  << "7. Найти сеанс по ID\n"
                  << "8. Найти абонемент по ID\n"
                  << "9. Найти посещение по ID\n"
                  << "10. Изменить сеанс без посещений\n"
                  << "11. Изменить владельца и цену абонемента\n"
                  << "12. Перенести посещение на другой сеанс\n"
                  << "13. Удалить сеанс\n"
                  << "14. Удалить абонемент\n"
                  << "15. Удалить посещение и вернуть доступный вход\n"
                  << "16. Выбрать абонементы по критерию\n"
                  << "17. Посчитать абонементы по критерию\n"
                  << "18. Топ-N по числу посещений\n"
                  << "19. Удалить абонементы по критерию\n"
                  << "20. Показать доступные виды и критерии\n"
                  << "0. Выход\n";
}

void ConsoleInterface::execute(int action) {
    switch (action) {
        case 1: {
            auto film = this->input_line("Название фильма: ");
            auto start = parse_date(this->input_line("Начало (ГГГГ-ММ-ДД ЧЧ:ММ): "));
            auto end = parse_date(this->input_line("Окончание (ГГГГ-ММ-ДД ЧЧ:ММ): "));
            this->commands_.add_session(std::move(film), start, end);
            break;
        }
        case 2: {
            for (std::size_t i = 0; i < this->abonement_factories_.size(); ++i) {
                this->output_ << i + 1 << ". " << this->abonement_factories_[i]->name() << '\n';
            }
            const auto& factory = *this->abonement_factories_.at(this->input_index(this->abonement_factories_.size()));
            auto owner = this->input_line("ФИО владельца: ");
            double price = parse_number(this->input_line("Цена абонемента: "));
            this->commands_.add_abonement(factory, std::move(owner), price, current_time());
            break;
        }
        case 3: {
            if (this->queries_.sessions().empty() or this->queries_.abonements().empty()) {
                throw std::invalid_argument("Сначала добавьте сеанс и абонемент");
            }
            int abonement_id = this->choose_abonement();
            int session_id = this->choose_session();
            this->commands_.register_visit(abonement_id, session_id);
            break;
        }
        case 4: {
            auto rows = this->queries_.sessions();
            if (rows.empty()) { this->output_ << "Список сеансов пуст.\n"; }
            std::for_each(rows.begin(), rows.end(), [this](const Session* row) { this->print_session(*row); });
            return;
        }
        case 5: this->print_abonements(this->queries_.abonements()); return;
        case 6: {
            auto rows = this->queries_.visits();
            if (rows.empty()) { this->output_ << "Список посещений пуст.\n"; }
            std::for_each(rows.begin(), rows.end(), [this](const Visit* row) { this->print_visit(*row); });
            return;
        }
        case 7: {
            if (this->queries_.sessions().empty()) { throw std::invalid_argument("Список сеансов пуст"); }
            this->print_session(this->queries_.find_session(this->input_id("ID сеанса: ")));
            return;
        }
        case 8: {
            if (this->queries_.abonements().empty()) { throw std::invalid_argument("Список абонементов пуст"); }
            int id = this->input_id("ID абонемента: ");
            this->print_abonement(this->queries_.find_abonement(id), this->queries_.visit_count(id));
            return;
        }
        case 9: {
            if (this->queries_.visits().empty()) { throw std::invalid_argument("Список посещений пуст"); }
            this->print_visit(this->queries_.find_visit(this->input_id("ID посещения: ")));
            return;
        }
        case 10: {
            int id = this->choose_session();
            auto film = this->input_line("Новое название фильма: ");
            auto start = parse_date(this->input_line("Новое начало (ГГГГ-ММ-ДД ЧЧ:ММ): "));
            auto end = parse_date(this->input_line("Новое окончание (ГГГГ-ММ-ДД ЧЧ:ММ): "));
            this->commands_.edit_session(id, std::move(film), start, end);
            break;
        }
        case 11: {
            int id = this->choose_abonement();
            auto owner = this->input_line("Новое ФИО: ");
            double price = parse_number(this->input_line("Новая цена: "));
            this->commands_.edit_abonement(id, std::move(owner), price);
            break;
        }
        case 12: {
            int id = this->choose_visit();
            int session_id = this->choose_session();
            this->commands_.edit_visit(id, session_id);
            break;
        }
        case 13: this->commands_.remove_session(this->choose_session()); break;
        case 14: this->commands_.remove_abonement(this->choose_abonement()); break;
        case 15: this->commands_.remove_visit(this->choose_visit()); break;
        case 16: {
            auto criterion = this->input_criterion();
            this->print_abonements(this->queries_.select(*criterion));
            return;
        }
        case 17: {
            auto criterion = this->input_criterion();
            this->output_ << "Найдено: " << this->queries_.count(*criterion) << '\n';
            return;
        }
        case 18: {
            int n = parse_integer(this->input_line("Количество N: "));
            if (n <= 0) { throw std::invalid_argument("N должно быть положительным"); }
            this->print_abonements(this->queries_.top(static_cast<std::size_t>(n)));
            return;
        }
        case 19: {
            auto criterion = this->input_criterion();
            this->commands_.remove_abonements(*criterion);
            break;
        }
        case 20: {
            this->output_ << "Виды абонементов:\n";
            for (std::size_t i = 0; i < this->abonement_factories_.size(); ++i) {
                this->output_ << i + 1 << ". " << this->abonement_factories_[i]->name() << '\n';
            }
            this->output_ << "Критерии поиска:\n";
            for (std::size_t i = 0; i < this->criterion_factories_.size(); ++i) {
                this->output_ << i + 1 << ". " << this->criterion_factories_[i]->name() << '\n';
            }
            return;
        }
        default: throw std::invalid_argument("Нет такого пункта меню");
    }
    this->output_ << "Операция выполнена.\n";
}

void ConsoleInterface::run() {
    this->output_ << std::setprecision(10)
                  << "Кинотеатр «Абонементы». Вариант 8.\n"
                  << "Все даты вводятся и показываются в UTC: ГГГГ-ММ-ДД ЧЧ:ММ.\n"
                  << "Абонемент действует с момента оформления, включая время окончания.\n"
                  << "Пересекающиеся сеансы допускаются. Повторное посещение того же сеанса запрещено.\n";
    while (true) {
        this->menu();
        try {
            int action = parse_integer(this->input_line("Действие: "));
            if (action == 0) { return; }
            this->execute(action);
        } catch (const std::exception& error) {
            if (this->input_.eof() or this->input_.bad()) { return; }
            this->output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}
