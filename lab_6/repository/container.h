#pragma once

#include <map>
#include <memory>
#include <vector>

#include "models/abonement.h"
#include "models/session.h"
#include "models/visit.h"

class CinemaReader {
    public:
        virtual ~CinemaReader();
        virtual const Session& session(int id) const = 0;
        virtual const Abonement& abonement(int id) const = 0;
        virtual const Visit& visit(int id) const = 0;
        virtual std::vector<const Session*> sessions() const = 0;
        virtual std::vector<const Abonement*> abonements() const = 0;
        virtual std::vector<const Visit*> visits() const = 0;
};

class CinemaRepository : public CinemaReader {
    public:
        virtual int next_session_id() const = 0;
        virtual int next_abonement_id() const = 0;
        virtual int next_visit_id() const = 0;
        virtual Abonement& mutable_abonement(int id) = 0;
        virtual void add_session(Session session) = 0;
        virtual void add_abonement(std::unique_ptr<Abonement> abonement) = 0;
        virtual void add_visit(Visit visit) = 0;
        virtual void update_session(Session session) = 0;
        virtual void update_visit(Visit visit) = 0;
        virtual void erase_session(int id) = 0;
        virtual void erase_abonement(int id) = 0;
        virtual void erase_visit(int id) = 0;
};

class MemoryRepository final : public CinemaRepository {
    private:
        std::map<int, Session> sessions_;
        std::map<int, std::unique_ptr<Abonement>> abonements_;
        std::map<int, Visit> visits_;
        int session_id_;
        int abonement_id_;
        int visit_id_;

    public:
        MemoryRepository();
        const Session& session(int id) const override;
        const Abonement& abonement(int id) const override;
        const Visit& visit(int id) const override;
        std::vector<const Session*> sessions() const override;
        std::vector<const Abonement*> abonements() const override;
        std::vector<const Visit*> visits() const override;
        int next_session_id() const override;
        int next_abonement_id() const override;
        int next_visit_id() const override;
        Abonement& mutable_abonement(int id) override;
        void add_session(Session session) override;
        void add_abonement(std::unique_ptr<Abonement> abonement) override;
        void add_visit(Visit visit) override;
        void update_session(Session session) override;
        void update_visit(Visit visit) override;
        void erase_session(int id) override;
        void erase_abonement(int id) override;
        void erase_visit(int id) override;
};
