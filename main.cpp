#include <iostream>
#include "LockerCell.h"


int main() {
    LockerCell cell(1);
    std::cout << cell.store(Parcel{"sf0001","zhangsna","1000001"}) << std::endl;
    return 0;
}
