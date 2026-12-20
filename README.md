# shape_demo

C11 面向对象示例：Shape 基类 + Circle/Rect/Square 派生类，用手写 vtable 实现虚函数分发。

## 构建

    make 
    #或
    make all

## 运行

    make run

## 清理
    make clean
    make purge #清理全部

## 结构

- shape.h/.c   基类 Shape 与 VTable
- circle.h/.c  Circle（半径）
- rect.h/.c    Rect（长宽，私有数据 RectPrivate）
- square.h/.c  Square 继承 Rect，复用 area/perimeter，覆盖 draw/destroy
- main.c        测试用例（含非法参数拒绝）

## 验证

    valgrind --leak-check=full --error-exitcode=1 ./shape