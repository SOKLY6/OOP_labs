#pragma once

class Visit final {
    private:
        int id_;
        int abonement_id_;
        int session_id_;

    public:
        Visit(int id, int abonement_id, int session_id);
        int GetId() const;
        int GetAbonementId() const;
        int GetSessionId() const;
};
