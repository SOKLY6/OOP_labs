#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>

#include "route.h"
#include "route_selection.h"

class RouteCriterion;

class RouteTree final {
    private:
        struct Node;
        std::unique_ptr<Node> root_;
        std::size_t size_;

        static std::size_t node_height(const Node* node);
        static void collect(const Node* node, const RouteCriterion& criterion,
                            RouteSelection& result);
        static void print_node(std::ostream& out, const Node* node, bool reverse);

    public:
        RouteTree();
        RouteTree(const RouteTree& other) = delete;
        RouteTree& operator=(const RouteTree& other) = delete;
        RouteTree(RouteTree&& other) noexcept;
        RouteTree& operator=(RouteTree&& other) noexcept;
        ~RouteTree();

        std::size_t size() const;
        std::size_t height() const;
        bool empty() const;

        bool insert(const Route& route);
        bool remove(const Route& key);
        std::weak_ptr<const Route> find(const Route& key) const;
        void clear() noexcept;

        RouteSelection select(const RouteCriterion& criterion) const;
        void print(std::ostream& out, bool reverse = false) const;
};
