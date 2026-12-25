#include "market/share.hpp"


Share::Share(double price, Date current_date) {
    this->buy_date = current_date;
    this->price = price;
}
