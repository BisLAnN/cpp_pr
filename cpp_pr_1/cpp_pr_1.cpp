// cpp_pr_1.cpp: определяет точку входа для приложения.
//

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <cstdio>

using namespace std;

// 1
class Rectangle {
private:
    double length;
    double width;
public:
    Rectangle(double l, double w) : length(l), width(w) {}
    double getP() const { return 2 * (length + width); }
    double getS() const { return length * width; }
    double getD() const { return std::sqrt(length * length + width * width); }
};

// 2
class DateTime {
private:
    int year, month, day, hour, minute, second;

    static bool isLeapYear(int y) {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    static int daysInMonth(int y, int m) {
        if (m == 2) return isLeapYear(y) ? 29 : 28;
        if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
        return 31;
    }

    void normalize() {
        while (second < 0) { second += 60; minute--; }
        while (minute < 0) { minute += 60; hour--; }
        while (hour < 0) { hour += 24; day--; }
        while (day < 1) {
            month--;
            if (month < 1) { month = 12; year--; }
            day += daysInMonth(year, month);
        }
        while (month > 12) { month -= 12; year++; }
        while (second >= 60) { second -= 60; minute++; }
        while (minute >= 60) { minute -= 60; hour++; }
        while (hour >= 24) { hour -= 24; day++; }
        while (day > daysInMonth(year, month)) {
            day -= daysInMonth(year, month);
            month++;
            if (month > 12) { month = 1; year++; }
        }
    }

public:
    DateTime(int y, int m, int d, int h = 0, int min = 0, int s = 0)
        : year(y), month(m), day(d), hour(h), minute(min), second(s) {
        normalize();
    }

    DateTime(const std::string& isoStr) {
        if (isoStr.length() != 15 || isoStr[8] != 'T')
            throw std::invalid_argument("Не соответсвует формату ISO");
        year = std::stoi(isoStr.substr(0, 4));
        month = std::stoi(isoStr.substr(4, 2));
        day = std::stoi(isoStr.substr(6, 2));
        hour = std::stoi(isoStr.substr(9, 2));
        minute = std::stoi(isoStr.substr(11, 2));
        second = std::stoi(isoStr.substr(13, 2));
        normalize();
    }

    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }

    std::string getDate() const {
        char buf[9];
        snprintf(buf, sizeof(buf), "%04d%02d%02d", year, month, day);
        return std::string(buf);
    }

    std::string getTime() const {
        char buf[7];
        snprintf(buf, sizeof(buf), "%02d%02d%02d", hour, minute, second);
        return std::string(buf);
    }

    std::string getDateTime() const {
        return getDate() + "T" + getTime();
    }

    bool operator>(const DateTime& other) const {
        if (year != other.year) return year > other.year;
        if (month != other.month) return month > other.month;
        if (day != other.day) return day > other.day;
        if (hour != other.hour) return hour > other.hour;
        if (minute != other.minute) return minute > other.minute;
        return second > other.second;
    }

    bool operator<(const DateTime& other) const {
        return other > *this;
    }

    bool operator==(const DateTime& other) const {
        return year == other.year && month == other.month && day == other.day &&
            hour == other.hour && minute == other.minute && second == other.second;
    }

    DateTime operator+(const DateTime& other) const {
        DateTime result(*this);
        result.second += other.second;
        result.minute += other.minute;
        result.hour += other.hour;
        result.day += other.day;
        result.month += other.month;
        result.year += other.year;
        result.normalize();
        return result;
    }

    DateTime operator-(const DateTime& other) const {
        DateTime result(*this);
        result.second -= other.second;
        result.minute -= other.minute;
        result.hour -= other.hour;
        result.day -= other.day;
        result.month -= other.month;
        result.year -= other.year;
        result.normalize();
        return result;
    }
};

// 3
class Client {
private:
    std::string firstName;
    std::string lastName;
    DateTime birthDate;
    int id;
    static int nextId;
public:
    Client(std::string fn, std::string ln, DateTime bd)
        : firstName(fn), lastName(ln), birthDate(bd), id(nextId++) {}

    int getId() const { return id; }

    std::string getInfo() const {
        return firstName + " " + lastName + " (ID: " + std::to_string(id) +
            ", Дата рождения: " + birthDate.getDate() + ")";
    }

    int getAgeAtDate(const DateTime& date) const {
        int age = date.getYear() - birthDate.getYear();
        if (date.getMonth() < birthDate.getMonth() ||
            (date.getMonth() == birthDate.getMonth() && date.getDay() < birthDate.getDay())) {
            age--;
        }
        return age;
    }
};
int Client::nextId = 1;

class Deposit {
private:
    int clientId;
    double amount;
    double interestRate;
    DateTime startDate;
    int termMonths;
public:
    Deposit(int cid, double amt, double rate, DateTime sd, int months)
        : clientId(cid), amount(amt), interestRate(rate), startDate(sd), termMonths(months) {}

    int getClientId() const { return clientId; }

    double calculateTotalInterest() const {
        return amount * interestRate * termMonths / 12;
    }

    double calculateTotalAmount() const {
        return amount + calculateTotalInterest();
    }

    DateTime getStartDate() const { return startDate; }
    DateTime getEndDate() const {
        return startDate + DateTime(0, termMonths, 0);
    }


    bool isActiveAtDate(const DateTime& date) const {
        return date > startDate && date < getEndDate();
    }

    std::string getInfo() const {
        return "Вклад: Сумма " + std::to_string(amount) +
            ", Ставка " + std::to_string(interestRate * 100) +
            "%, Дата начала " + startDate.getDate() +
            ", Дата окончания " + getEndDate().getDate() +
            ", Доход " + std::to_string(calculateTotalInterest()) +
            ", Итого " + std::to_string(calculateTotalAmount());
    }
};

class Loan {
private:
    int clientId;
    double amount;
    double interestRate;
    DateTime startDate;
    int termMonths;
public:
    Loan(int cid, double amt, double rate, DateTime sd, int tm)
        : clientId(cid), amount(amt), interestRate(rate), startDate(sd), termMonths(tm) {}

    int getClientId() const { return clientId; }

    double calculateMonthlyPayment() const {
        double monthlyRate = interestRate / 12;
        return amount * monthlyRate * std::pow(1 + monthlyRate, termMonths) /
            (std::pow(1 + monthlyRate, termMonths) - 1);
    }

    double calculateTotalInterest() const {
        return calculateMonthlyPayment() * termMonths - amount;
    }

    double calculateTotalAmount() const {
        return amount + calculateTotalInterest();
    }

    DateTime getStartDate() const { return startDate; }
    DateTime getEndDate() const {
        return startDate + DateTime(0, termMonths, 0);
    }

    DateTime getNextPaymentDate(const DateTime& currentDate) const {

        int monthsPassed = (currentDate.getYear() - startDate.getYear()) * 12 +
            (currentDate.getMonth() - startDate.getMonth());

        if (monthsPassed >= termMonths) return getEndDate();

        return startDate + DateTime(0, monthsPassed + 1, 0);
    }

    void printPaymentSchedule() const {
        double balance = amount;
        double monthlyPayment = calculateMonthlyPayment();
        double totalInterest = 0;

        std::cout << "\nГрафик платежей по кредиту:" << std::endl;
        std::cout << "Дата начала: " << startDate.getDate() << std::endl;
        std::cout << "Дата окончания: " << getEndDate().getDate() << std::endl;
        std::cout << "Ежемесячный платеж: " << monthlyPayment << std::endl;
        std::cout << "----------------------------------------" << std::endl;

        for (int i = 1; i <= termMonths; i++) {
            DateTime paymentDate = startDate + DateTime(0, i, 0);
            double interest = balance * interestRate / 12;
            double principal = monthlyPayment - interest;
            balance -= principal;
            totalInterest += interest;

            std::cout << "Платеж " << i << " (" << paymentDate.getDate() << "):\n"
                << "  Основной долг: " << principal << "\n"
                << "  Проценты: " << interest << "\n"
                << "  Остаток: " << balance << "\n"
                << "  ----------------------------------------" << std::endl;
        }
        std::cout << "Общая сумма процентов: " << totalInterest << std::endl;
        std::cout << "Общая сумма к возврату: " << calculateTotalAmount() << std::endl;
    }

    std::string getInfo() const {
        return "Кредит: Сумма " + std::to_string(amount) +
            ", Ставка " + std::to_string(interestRate * 100) +
            "%, Срок " + std::to_string(termMonths) +
            " мес., Дата начала " + startDate.getDate() +
            ", Дата окончания " + getEndDate().getDate() +
            ", Ежемесячный платеж " + std::to_string(calculateMonthlyPayment()) +
            ", Общая переплата " + std::to_string(calculateTotalInterest()) +
            ", Итого к возврату " + std::to_string(calculateTotalAmount());
    }
};

class Bank {
private:
    std::vector<Client> clients;
    std::vector<Deposit> deposits;
    std::vector<Loan> loans;
    DateTime currentDate;

public:
    Bank() : currentDate(2025, 9, 18) {}

    void setCurrentDate(const DateTime& date) {
        currentDate = date;
    }

    void addClient(const Client& client) {
        if (client.getAgeAtDate(currentDate) < 18) {
            std::cout << "Ошибка: клиент должен быть совершеннолетним!\n" << std::endl;
            return;
        }

        clients.push_back(client);
        std::cout << "Клиент добавлен: " << client.getInfo() << "\n" << std::endl;
    }

    void addDeposit(const Deposit& deposit) {
        if (deposit.getStartDate() < currentDate) {
            std::cout << "Ошибка: дата начала вклада не может быть в прошлом!\n" << std::endl;
            return;
        }

        deposits.push_back(deposit);
        std::cout << "Вклад добавлен: " << deposit.getInfo() << "\n" << std::endl;
    }

    void addLoan(const Loan& loan) {
        if (loan.getStartDate() < currentDate) {
            std::cout << "Ошибка: дата начала кредита не может быть в прошлом!\n" << std::endl;
            return;
        }

        loans.push_back(loan);
        std::cout << "Кредит добавлен: " << loan.getInfo() << "\n" << std::endl;
    }

    void printClientInfo(int clientId) const {
        for (const auto& client : clients) {
            if (client.getId() == clientId) {
                std::cout << "========================================" << std::endl;
                std::cout << "Информация о клиенте: " << client.getInfo() << std::endl;
                std::cout << "Возраст: " << client.getAgeAtDate(currentDate) << " лет" << std::endl;
                std::cout << "----------------------------------------" << std::endl;

                std::cout << "Вклады:" << std::endl;
                bool hasDeposits = false;
                for (const auto& deposit : deposits) {
                    if (deposit.getClientId() == clientId) {
                        std::cout << "  " << deposit.getInfo() << std::endl;
                        std::cout << "  Статус: " <<
                            (deposit.isActiveAtDate(currentDate) ? "Активен" : "Не активен") << std::endl;
                        std::cout << "  ----------------------------------------" << std::endl;
                        hasDeposits = true;
                    }
                }
                if (!hasDeposits) {
                    std::cout << "  У клиента нет вкладов" << std::endl;
                    std::cout << "  ----------------------------------------" << std::endl;
                }

                std::cout << "Кредиты:" << std::endl;
                bool hasLoans = false;
                for (const auto& loan : loans) {
                    if (loan.getClientId() == clientId) {
                        std::cout << "  " << loan.getInfo() << std::endl;
                        std::cout << "  Следующий платеж: " << loan.getNextPaymentDate(currentDate).getDate() << std::endl;
                        std::cout << "  ----------------------------------------" << std::endl;
                        hasLoans = true;
                    }
                }
                if (!hasLoans) {
                    std::cout << "  У клиента нет кредитов" << std::endl;
                    std::cout << "  ----------------------------------------" << std::endl;
                }
                std::cout << "========================================\n" << std::endl;

                return;
            }
        }
        std::cout << "Клиент с ID " << clientId << " не найден!\n" << std::endl;
    }

    void printAllClients() const {
        std::cout << "========================================" << std::endl;
        std::cout << "Все клиенты банка (на дату " << currentDate.getDate() << "):" << std::endl;
        std::cout << "----------------------------------------" << std::endl;
        for (const auto& client : clients) {
            std::cout << "  " << client.getInfo() << std::endl;
            std::cout << "  ----------------------------------------" << std::endl;
        }
        std::cout << "========================================\n" << std::endl;
    }
};

int main() {
    std::setlocale(LC_ALL, "");
    cout << "====== 1 ======\n" << endl;

    double a, b;
    cout << "Введите длину стороны a: ";
    cin >> a;
    cout << "Введите длину стороны b: ";
    cin >> b;

    if (a <= 0 || b <= 0) {
        cout << "Ошибка! Стороны должны быть положительными числами!" << endl;
        return 1;
    }

    Rectangle rect(a, b);
    cout << "\nПериметр прямоугольника: " << rect.getP() << " см." << endl;
    cout << "Площадь прямоугольника: " << rect.getS() << " кв. см." << endl;
    cout << "Диагональ прямоугольника: " << rect.getD() << " см." << endl << endl;

    cout << "====== 2 ======\n" << endl;
    DateTime firstDateTime("20250918T120000");
    DateTime secondDateTime(2025, 9, 19, 14, 30, 0);

    cout << "Дата 1: " << firstDateTime.getDateTime() << endl;
    cout << "Дата 2: " << secondDateTime.getDateTime() << endl;

    DateTime thirdDateTime = secondDateTime + DateTime(0, 1, 5);
    cout << "Дата 2 + 1 месяц 5 дней: " << thirdDateTime.getDateTime() << endl << endl;

    cout << "====== 3 ======\n" << endl;
    Bank bank;

    Client firstClient("Иван", "Иванов", DateTime(1990, 5, 15));
    Client secondClient("Петр", "Петров", DateTime(1985, 8, 20));

    bank.addClient(firstClient);
    bank.addClient(secondClient);

    Deposit firstDeposit(
        firstClient.getId(),
        100000,
        0.05,
        DateTime(2025, 10, 1),
        12
    );

    Loan firstLoan(
        secondClient.getId(),
        500000,
        0.12,
        DateTime(2025, 10, 1),
        24
    );

    bank.addDeposit(firstDeposit);
    bank.addLoan(firstLoan);

    bank.printClientInfo(firstClient.getId());
    bank.printClientInfo(secondClient.getId());

    firstLoan.printPaymentSchedule();

    cout << "\n====== Все клиенты банка ======" << endl;
    bank.printAllClients();

    return 0;
}