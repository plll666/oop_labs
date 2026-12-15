#pragma once

#include <cstddef>
#include <iostream>
#include <memory>

#include "product.hpp"
#include "selection.hpp"

class Criterion;

class Tree {
public:
    Tree() noexcept;

    Tree(const Tree& other) = delete;
    Tree& operator=(const Tree& other) = delete;

    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;

    ~Tree();

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    std::size_t height() const;

    bool insert(const Product& product);

    std::weak_ptr<const Product> find(const Product& key) const;

    bool remove(const Product& key);

    void printInOrder(std::ostream& out = std::cout) const;
    void printReverseOrder(std::ostream& out = std::cout) const;

    Selection select(const Criterion& criterion) const;

private:
    struct Node;

    static bool insertImpl(std::unique_ptr<Node>& node, const Product& product);
    static std::weak_ptr<const Product> findImpl(const Node* node, const Product& key);
    static std::size_t heightImpl(const Node* node);
    static void inOrderImpl(const Node* node, std::ostream& out);
    static void reverseOrderImpl(const Node* node, std::ostream& out);
    static void selectImpl(const Node* node, const Criterion& criterion, Selection& result);
    static std::shared_ptr<Product> extractMin(std::unique_ptr<Node>& node);
    static bool removeImpl(std::unique_ptr<Node>& node, const Product& key);

    std::unique_ptr<Node> root_;
    std::size_t size_;
};
