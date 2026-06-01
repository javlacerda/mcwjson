#include "NVObjBase.h"

NVObjBase::NVObjBase(qobjinst objinst)
{
    mObjInst = objinst;
}

NVObjBase::~NVObjBase()
{
}

qobjinst NVObjBase::getInstance() const
{ 
    return mObjInst; 
}
