#include "repository/container.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>

CinemaReader::~CinemaReader() = default;

MemoryRepository::MemoryRepository() : session_id_(1), abonement_id_(1), visit_id_(1) {}

const Session& MemoryRepository::session(int id) const { return this->sessions_.at(id); }
const Abonement& MemoryRepository::abonement(int id) const { return *this->abonements_.at(id); }
const Visit& MemoryRepository::visit(int id) const { return this->visits_.at(id); }
Abonement& MemoryRepository::mutable_abonement(int id) { return *this->abonements_.at(id); }
int MemoryRepository::next_session_id() const { return this->session_id_; }
int MemoryRepository::next_abonement_id() const { return this->abonement_id_; }
int MemoryRepository::next_visit_id() const { return this->visit_id_; }

std::vector<const Session*> MemoryRepository::sessions() const {
    std::vector<const Session*> result;
    result.reserve(this->sessions_.size());
    std::transform(this->sessions_.begin(), this->sessions_.end(), std::back_inserter(result),
                   [](const auto& entry) { return &entry.second; });
    return result;
}

std::vector<const Abonement*> MemoryRepository::abonements() const {
    std::vector<const Abonement*> result;
    result.reserve(this->abonements_.size());
    std::transform(this->abonements_.begin(), this->abonements_.end(), std::back_inserter(result),
                   [](const auto& entry) { return entry.second.get(); });
    return result;
}

std::vector<const Visit*> MemoryRepository::visits() const {
    std::vector<const Visit*> result;
    result.reserve(this->visits_.size());
    std::transform(this->visits_.begin(), this->visits_.end(), std::back_inserter(result),
                   [](const auto& entry) { return &entry.second; });
    return result;
}

void MemoryRepository::add_session(Session session) {
    int id = session.GetId();
    if (id != this->session_id_ or id == std::numeric_limits<int>::max()) {
        throw std::invalid_argument("Неверный новый ID сеанса");
    }
    this->sessions_.emplace(id, std::move(session));
    ++this->session_id_;
}

void MemoryRepository::add_abonement(std::unique_ptr<Abonement> abonement) {
    if (not abonement) { throw std::invalid_argument("Пустой абонемент"); }
    int id = abonement->GetId();
    if (id != this->abonement_id_ or id == std::numeric_limits<int>::max()) {
        throw std::invalid_argument("Неверный новый ID абонемента");
    }
    this->abonements_.emplace(id, std::move(abonement));
    ++this->abonement_id_;
}

void MemoryRepository::add_visit(Visit visit) {
    int id = visit.GetId();
    if (id != this->visit_id_ or id == std::numeric_limits<int>::max()) {
        throw std::invalid_argument("Неверный новый ID посещения");
    }
    this->abonement(visit.GetAbonementId());
    this->session(visit.GetSessionId());
    this->visits_.emplace(id, visit);
    ++this->visit_id_;
}

void MemoryRepository::update_session(Session session) {
    this->sessions_.at(session.GetId()) = std::move(session);
}

void MemoryRepository::update_visit(Visit visit) {
    this->abonement(visit.GetAbonementId());
    this->session(visit.GetSessionId());
    this->visits_.at(visit.GetId()) = visit;
}

void MemoryRepository::erase_session(int id) {
    this->session(id);
    this->sessions_.erase(id);
}
void MemoryRepository::erase_abonement(int id) {
    this->abonement(id);
    this->abonements_.erase(id);
}
void MemoryRepository::erase_visit(int id) {
    this->visit(id);
    this->visits_.erase(id);
}
