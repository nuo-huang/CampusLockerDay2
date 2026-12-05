#include "LockerService.h"
#include "algorithm"


LockerService::LockerService() :nextCode_(100001){
    for (int id =1; id <= 12; ++id) {
        cells_.emplace_back(id);
    }

}

bool LockerService::hasTrackingNumber(const std::string& number) const {
    for (const LockerCell& cell : cells_) {
        if (cell.hasTrackingNumber(number)) {
            return true;
        }
    }
    return false;
}

//投递的时候依次检查，输入，重复，找空的格口，最后写入包裹
OperationResult LockerService::deliver(const std::string& number,
    const std::string& receiver) {
    if (number.empty() || receiver.empty()) {
        return {ResultCode::InvalidInput,-1,""};
    }

    //如果已经有相同单号的时候返回，避免重复投递
    if (hasTrackingNumber(number)) {
        return {ResultCode::DuplicateTrackingNumber,-1,""};
    }

    for ( LockerCell& cell : cells_) {
        if (cell.isFree()) {
            //生成取件码
            if (nextCode_ > 999999) {
                return {ResultCode::CodeRangeExhausted,-1,""};
            }

            std::string code = std::to_string(nextCode_);
            //封装包裹信息
            Parcel parcel{number,receiver,code};

            if (!cell.store(parcel)) {
                return {ResultCode::InvalidInput,-1,""};
            }
            ++nextCode_;
            return {ResultCode::Success,cell.id(),code};
        }
    }

    return {ResultCode::Full,-1,""};
}

OperationResult  LockerService::pickup(const std::string& code) {
    if (code.empty()) {
        return {ResultCode::InvalidInput,-1,""};
    }

    for (LockerCell& cell : cells_) {
        if (cell.matchsPickupCode(code)) {
            int id = cell.id();
            //取件完成以后格口是需要被释放的
            cell.take();
            return{ResultCode::Success,id,""};
        }
    }

    return {ResultCode::PickupCoedNotFound,-1,""};
}

int LockerService::freeCount() const{
    int count  = 0;
    //使用只读引用在遍历
    for (const LockerCell& cell : cells_) {
        if (cell.isFree()) {
            ++count;
        }
    }

    return count;
}

int LockerService::capacity() const {
    //将返回的数据转换为整型
    return static_cast<int>(cells_.size());
}

//快照
std::vector<LockerCell> LockerService::snapshot() const {
    return cells_;
}


