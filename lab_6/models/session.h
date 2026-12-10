#pragma once

#include <string>

#include "models/date_time.h"

class Session final {
    private:
        int id_;
        std::string film_;
        DateTime start_;
        DateTime end_;

    public:
        Session(int id, std::string film, DateTime start, DateTime end);
        int GetId() const;
        const std::string& GetFilm() const;
        DateTime GetStart() const;
        DateTime GetEnd() const;
};
