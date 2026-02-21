#include "displaymeta.hpp"

rect rect::absolute(int left, int top, int right, int bottom)
{
    rect res = { left, top, right - left, bottom - top};
    return res;
}