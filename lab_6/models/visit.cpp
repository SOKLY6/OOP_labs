#include "models/visit.h"

#include <stdexcept>

Visit::Visit(int id, int abonement_id, int session_id)
    : id_(id), abonement_id_(abonement_id), session_id_(session_id) {
    if (id <= 0 or abonement_id <= 0 or session_id <= 0) {
        throw std::invalid_argument("ID должны быть положительными");
    }
}

int Visit::GetId() const { return this->id_; }
int Visit::GetAbonementId() const { return this->abonement_id_; }
int Visit::GetSessionId() const { return this->session_id_; }
