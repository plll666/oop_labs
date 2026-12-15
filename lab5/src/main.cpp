#include <cstddef>
#include <iostream>

#include "criterion.hpp"
#include "product.hpp"
#include "selection.hpp"
#include "tree.hpp"

namespace {

void printSelection(const Selection& selection, std::ostream& out) {
    out << "Размер выборки: " << selection.size() << '\n';

    std::size_t expired = 0;

    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (std::shared_ptr<const Product> product = selection[i].lock()) {
            out << *product << '\n';
        } else {
            ++expired;
            out << "<истёкшая ссылка>\n";
        }
    }

    out << "Истёкших ссылок: " << expired << '\n';
}

}

int main() {
    Tree tree;

    tree.insert(Product("Ноутбук", "Электроника", 75000.0));
    tree.insert(Product("Мышь", "Аксессуары", 1500.0));
    tree.insert(Product("Клавиатура", "Аксессуары", 3500.0));
    tree.insert(Product("Монитор", "Электроника", 25000.0));
    tree.insert(Product("Наушники", "Аудио", 8000.0));
    tree.insert(Product("Кабель", "Аксессуары", 300.0));

    std::cout << "Симметричный обход (" << tree.size() << " записей):\n";
    tree.printInOrder(std::cout);

    std::cout << "\nОбратный обход:\n";
    tree.printReverseOrder(std::cout);

    const PriceCriterion priceCriterion(10000.0);
    Selection selection = tree.select(priceCriterion);

    std::cout << "\nВыборка по критерию (цена < 10000):\n";
    printSelection(selection, std::cout);

    if (tree.remove(Product(3500.0))) {
        std::cout << "\nУдалена запись с ценой 3500.\n";
    }

    std::cout << "Выборка после удаления (размер не изменился):\n";
    printSelection(selection, std::cout);

    std::cout << "\nЗаписей в дереве: " << tree.size() << '\n';
    std::cout << "Высота дерева: " << tree.height() << '\n';
    std::cout << "Живых экземпляров Product: "
              << Product::getAliveCount() << '\n';

    return 0;
}
