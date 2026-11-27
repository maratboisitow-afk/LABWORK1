#include <iostream>
#include <string>
#include <iomanip>


void checkBenefit(int grade, bool isLargeFamily, bool& hasBenefit, std::string& benefitType);

void formMenu(int dishChoice, const std::string& benefitType, std::string& menuName, double& basePrice);

void calculateMeals(double basePrice, const std::string& benefitType, int days, double& totalCost, std::string& paymentInfo);


void checkBenefit(int grade, bool isLargeFamily, bool& hasBenefit, std::string& benefitType) {
    if (grade >= 1 && grade <= 4) {
        hasBenefit = true;
        benefitType = "Льгота для младших классов (1-4)";
    }
    else if (isLargeFamily) {
        hasBenefit = true;
        benefitType = "Льгота для многодетных семей";
    }
    else {
        hasBenefit = false;
        benefitType = "Без льготы (полная стоимость)";
    }
}

void formMenu(int dishChoice, const std::string& benefitType, std::string& menuName, double& basePrice) {
    switch (dishChoice) {
    case 1:
        menuName = "Комплексный обед №1 (Суп, котлета, гарнир, компот)";
        basePrice = 150.0;
        break;
    case 2:
        menuName = "Комплексный обед №2 (Борщ, рыба, салат, чай)";
        basePrice = 180.0;
        break;
    case 3:
        menuName = "Завтрак (Каша, бутерброд, какао)";
        basePrice = 100.0;
        break;
    default:
        menuName = "Блюдо не выбрано";
        basePrice = 0.0;
        break;
    }

    if (basePrice > 0 && benefitType != "Без льготы (полная стоимость)") {
        menuName += " [ЛЬГОТНОЕ]";
    }
}

void calculateMeals(double basePrice, const std::string& benefitType, int days, double& totalCost, std::string& paymentInfo) {
    double dailyCost = basePrice;

    if (benefitType == "Льгота для младших классов (1-4)" || benefitType == "Льгота для многодетных семей") {
        dailyCost = basePrice * 0.5;
        paymentInfo = "Оплата со скидкой 50%";
    }
    else {
        paymentInfo = "Полная оплата";
    }

    totalCost = dailyCost * days;
}


int main() {
    std::cout << "=== СИСТЕМА УЧЁТА ПИТАНИЯ В ШКОЛЬНОЙ СТОЛОВОЙ ===" << std::endl;

    int grade;
    std::cout << "Введите класс ученика (1-11): ";
    std::cin >> grade;

    int largeFamilyInput;
    std::cout << "Ученик из многодетной семьи? (1 - да, 0 - нет): ";
    std::cin >> largeFamilyInput;
    bool isLargeFamily = (largeFamilyInput == 1);

    int dishChoice;
    std::cout << "\nВыберите блюдо:" << std::endl;
    std::cout << "1 - Комплексный обед №1 (150 руб.)" << std::endl;
    std::cout << "2 - Комплексный обед №2 (180 руб.)" << std::endl;
    std::cout << "3 - Завтрак (100 руб.)" << std::endl;
    std::cout << "Ваш выбор: ";
    std::cin >> dishChoice;

    int days;
    std::cout << "На сколько дней рассчитывается питание? ";
    std::cin >> days;

    bool hasBenefit;
    std::string benefitType;
    std::string menuName;
    double basePrice;
    double totalCost;
    std::string paymentInfo;

    checkBenefit(grade, isLargeFamily, hasBenefit, benefitType);
    formMenu(dishChoice, benefitType, menuName, basePrice);
    calculateMeals(basePrice, benefitType, days, totalCost, paymentInfo);

    std::cout << "\n=== РЕЗУЛЬТАТЫ ===" << std::endl;
    std::cout << "Статус льготы: " << benefitType << std::endl;
    std::cout << "Меню: " << menuName << std::endl;
    std::cout << "Базовая стоимость одного дня: " << basePrice << " руб." << std::endl;
    std::cout << "Тип оплаты: " << paymentInfo << std::endl;
    std::cout << "Итоговая стоимость за " << days << " дн.: " << std::fixed << std::setprecision(2) << totalCost << " руб." << std::endl;

    return 0;
}