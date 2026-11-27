#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct MenuNode {
    string name;               
    int calories;               
    vector<MenuNode*> children; 

    MenuNode(string n, int cal) : name(n), calories(cal) {}
};

void addChild(MenuNode* parent, MenuNode* child) {
    parent->children.push_back(child);
}

MenuNode* buildTree() {
    MenuNode* root = new MenuNode("Меню школьной столовой", 0);

    MenuNode* primary = new MenuNode("Начальная школа (1-4 кл)", 0);
    MenuNode* middle = new MenuNode("Средняя школа (5-8 кл)", 0);
    MenuNode* high = new MenuNode("Старшая школа (9-11 кл)", 0);
    addChild(root, primary);
    addChild(root, middle);
    addChild(root, high);

    MenuNode* primaryStandard = new MenuNode("Обычное меню", 0);
    MenuNode* primaryBenefit = new MenuNode("Льготное меню", 0);
    addChild(primary, primaryStandard);
    addChild(primary, primaryBenefit);

    addChild(primaryStandard, new MenuNode("Суп куриный", 150));
    addChild(primaryStandard, new MenuNode("Пюре с котлетой", 300));
    addChild(primaryStandard, new MenuNode("Компот", 80));

    addChild(primaryBenefit, new MenuNode("Суп овощной", 100));
    addChild(primaryBenefit, new MenuNode("Каша гречневая", 200));
    addChild(primaryBenefit, new MenuNode("Чай с сахаром", 50));

    MenuNode* middleStandard = new MenuNode("Обычное меню", 0);
    addChild(middle, middleStandard);
    addChild(middleStandard, new MenuNode("Борщ", 250));

    return root;
}

int sumRecursive(MenuNode* node) {
    if (node == nullptr) return 0;

    int total = node->calories; 

    for (MenuNode* child : node->children) {
        total += sumRecursive(child);
    }

    return total;
}

int sumIterative(MenuNode* root) {
    if (root == nullptr) return 0;

    int total = 0;
    vector<MenuNode*> stack; 

    stack.push_back(root);

    while (!stack.empty()) {
        MenuNode* current = stack.back(); 
        stack.pop_back();                 

        total += current->calories;

        for (MenuNode* child : current->children) {
            stack.push_back(child);
        }
    }

    return total;
}

void deleteTree(MenuNode* node) {
    if (node == nullptr) return;
    for (MenuNode* child : node->children) {
        deleteTree(child);
    }
    delete node;
}

int main() {
    setlocale(LC_ALL, "Russian");

    MenuNode* root = buildTree();

    MenuNode* internalNode = root->children[0];

    cout << "ПРОВЕРКА ДЛЯ КОРНЯ (" << root->name << ")" << endl;
    int recRoot = sumRecursive(root);
    int iterRoot = sumIterative(root);

    cout << "Рекурсивно: " << recRoot << " ккал" << endl;
    cout << "Итеративно: " << iterRoot << " ккал" << endl;
    cout << "Результаты совпадают: " << (recRoot == iterRoot ? "ДА" : "НЕТ") << "\n" << endl;

    cout << "ПРОВЕРКА ДЛЯ ВНУТРЕННЕГО УЗЛА (" << internalNode->name << ")" << endl;
    int recInternal = sumRecursive(internalNode);
    int iterInternal = sumIterative(internalNode);

    cout << "Рекурсивно: " << recInternal << " ккал" << endl;
    cout << "Итеративно: " << iterInternal << " ккал" << endl;
    cout << "Результаты совпадают: " << (recInternal == iterInternal ? "ДА" : "НЕТ") << "\n" << endl;

    deleteTree(root);

    return 0;
}