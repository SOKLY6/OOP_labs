#include "route_tree.h"

#include <ostream>
#include <utility>

#include "route_criterion.h"

struct RouteTree::Node final {
    std::shared_ptr<Route> route_;
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;

    explicit Node(const Route& route);
};

RouteTree::Node::Node(const Route& route) : route_(std::make_shared<Route>(route)) {}

RouteTree::RouteTree() : root_(nullptr), size_(0) {}

RouteTree::RouteTree(RouteTree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

RouteTree& RouteTree::operator=(RouteTree&& other) noexcept {
    if (this != &other) {
        this->root_ = std::move(other.root_);
        this->size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

RouteTree::~RouteTree() = default;

std::size_t RouteTree::size() const {
    return this->size_;
}

std::size_t RouteTree::node_height(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    std::size_t left = RouteTree::node_height(node->left_.get());
    std::size_t right = RouteTree::node_height(node->right_.get());
    return 1 + (left > right ? left : right);
}

std::size_t RouteTree::height() const {
    return RouteTree::node_height(this->root_.get());
}

bool RouteTree::empty() const {
    return this->size_ == 0;
}

bool RouteTree::insert(const Route& route) {
    // link указывает на владельца текущего узла, но сам ничем не владеет.
    std::unique_ptr<Node>* link = &this->root_;
    while (*link) {
        if (route < *(*link)->route_) {
            link = &(*link)->left_;
        } else if (*(*link)->route_ < route) {
            link = &(*link)->right_;
        } else {
            return false;
        }
    }
    *link = std::make_unique<Node>(route);
    ++this->size_;
    return true;
}

std::weak_ptr<const Route> RouteTree::find(const Route& key) const {
    const Node* current = this->root_.get();
    while (current != nullptr) {
        if (key < *current->route_) {
            current = current->left_.get();
        } else if (*current->route_ < key) {
            current = current->right_.get();
        } else {
            return current->route_;
        }
    }
    return {};
}

bool RouteTree::remove(const Route& key) {
    std::unique_ptr<Node>* link = &this->root_;
    while (*link) {
        if (key < *(*link)->route_) {
            link = &(*link)->left_;
        } else if (*(*link)->route_ < key) {
            link = &(*link)->right_;
        } else {
            break;
        }
    }
    if (!*link) {
        return false;
    }

    if ((*link)->left_ && (*link)->right_) {
        std::unique_ptr<Node>* successor = &(*link)->right_;
        while ((*successor)->left_) {
            successor = &(*successor)->left_;
        }
        // Переносим саму запись: старые weak_ptr на преемника остаются рабочими.
        (*link)->route_ = std::move((*successor)->route_);
        auto removed = std::move(*successor);
        *successor = std::move(removed->right_);
    } else {
        // Сначала сохраняем узел, чтобы его ребёнок жил до конца переноса.
        auto removed = std::move(*link);
        if (removed->left_) {
            *link = std::move(removed->left_);
        } else {
            *link = std::move(removed->right_);
        }
    }
    --this->size_;
    return true;
}

void RouteTree::clear() noexcept {
    this->root_.reset();
    this->size_ = 0;
}

void RouteTree::collect(const Node* node, const RouteCriterion& criterion,
                        RouteSelection& result) {
    if (node == nullptr) {
        return;
    }
    RouteTree::collect(node->left_.get(), criterion, result);
    if (criterion.matches(*node->route_)) {
        result.add(node->route_);
    }
    RouteTree::collect(node->right_.get(), criterion, result);
}

RouteSelection RouteTree::select(const RouteCriterion& criterion) const {
    RouteSelection result;
    RouteTree::collect(this->root_.get(), criterion, result);
    return result;
}

void RouteTree::print_node(std::ostream& out, const Node* node, bool reverse) {
    if (node == nullptr) {
        return;
    }
    RouteTree::print_node(out, reverse ? node->right_.get() : node->left_.get(), reverse);
    out << *node->route_ << '\n';
    RouteTree::print_node(out, reverse ? node->left_.get() : node->right_.get(), reverse);
}

void RouteTree::print(std::ostream& out, bool reverse) const {
    RouteTree::print_node(out, this->root_.get(), reverse);
}
