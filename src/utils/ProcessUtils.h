//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_PROCESSUTILS_H
#define UNTITLED1_PROCESSUTILS_H
#include <functional>

class ProcessUtils {
public:
    static void setTimeout(const std::function<void()>& cb, int ms);
};

#endif //UNTITLED1_PROCESSUTILS_H
