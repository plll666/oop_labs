#include "tree.hpp"

#include <algorithm>
#include <utility>

#include "criterion.hpp"

struct Tree::Node {
    std::shared_ptr<Product> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(const Product& product)
        : data(std::make_shared<Product>(product)),
          left(nullptr),
          right(nullptr) {}
};

Tree::Tree() noexcept
    : root_(nullptr),
      size_(0) {}

Tree::Tree(Tree&& other) noexcept
    : root_(std::move(other.root_)),
      size_(other.size_) {
    other.size_ = 0;
}

Tree& Tree::operator=(Tree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;

        other.size_ = 0;
    }

    return *this;
}

Tree::~Tree() = default;

std::size_t Tree::size() const noexcept {
    return size_;
}

bool Tree::empty() const noexcept {
    return size_ == 0;
}

std::size_t Tree::height() const {
    return heightImpl(root_.get());
}

bool Tree::insert(const Product& product) {
    if (insertImpl(root_, product)) {
        ++size_;
        return true;
    }

    return false;
}

std::weak_ptr<const Product> Tree::find(const Product& key) const {
    return findImpl(root_.get(), key);
}

bool Tree::remove(const Product& key) {
    if (removeImpl(root_, key)) {
        --size_;
        return true;
    }

    return false;
}

void Tree::printInOrder(std::ostream& out) const {
    inOrderImpl(root_.get(), out);
}

void Tree::printReverseOrder(std::ostream& out) const {
    reverseOrderImpl(root_.get(), out);
}

Selection Tree::select(const Criterion& criterion) const {
    Selection result;
    selectImpl(root_.get(), criterion, result);

    return result;
}

bool Tree::insertImpl(std::unique_ptr<Node>& node, const Product& product) {
    if (!node) {
        node = std::make_unique<Node>(product);
        return true;
    }

    if (product < *node->data) {
        return insertImpl(node->left, product);
    }

    if (*node->data < product) {
        return insertImpl(node->right, product);
    }

    return false;
}

std::weak_ptr<const Product> Tree::findImpl(const Node* node,
                                            const Product& key) {
    if (!node) {
        return {};
    }

    if (key < *node->data) {
        return findImpl(node->left.get(), key);
    }

    if (*node->data < key) {
        return findImpl(node->right.get(), key);
    }

    return node->data;
}

std::size_t Tree::heightImpl(const Node* node) {
    if (!node) {
        return 0;
    }

    return 1 + std::max(heightImpl(node->left.get()),
                        heightImpl(node->right.get()));
}

void Tree::inOrderImpl(const Node* node, std::ostream& out) {
    if (!node) {
        return;
    }

    inOrderImpl(node->left.get(), out);
    out << *node->data << '\n';
    inOrderImpl(node->right.get(), out);
}

void Tree::reverseOrderImpl(const Node* node, std::ostream& out) {
    if (!node) {
        return;
    }

    reverseOrderImpl(node->right.get(), out);
    out << *node->data << '\n';
    reverseOrderImpl(node->left.get(), out);
}

void Tree::selectImpl(const Node* node,
                      const Criterion& criterion,
                      Selection& result) {
    if (!node) {
        return;
    }

    selectImpl(node->left.get(), criterion, result);

    if (criterion.matches(*node->data)) {
        result.push_back(node->data);
    }

    selectImpl(node->right.get(), criterion, result);
}

std::shared_ptr<Product> Tree::extractMin(std::unique_ptr<Node>& node) {
    if (node->left) {
        return extractMin(node->left);
    }

    std::shared_ptr<Product> product = std::move(node->data);
    std::unique_ptr<Node> oldNode = std::move(node);
    node = std::move(oldNode->right);

    return product;
}

bool Tree::removeImpl(std::unique_ptr<Node>& node, const Product& key) {
    if (!node) {
        return false;
    }

    if (key < *node->data) {
        return removeImpl(node->left, key);
    }

    if (*node->data < key) {
        return removeImpl(node->right, key);
    }

    if (!node->left) {
        std::unique_ptr<Node> oldNode = std::move(node);
        node = std::move(oldNode->right);
        return true;
    }

    if (!node->right) {
        std::unique_ptr<Node> oldNode = std::move(node);
        node = std::move(oldNode->left);
        return true;
    }

    node->data = extractMin(node->right);

    return true;
}
