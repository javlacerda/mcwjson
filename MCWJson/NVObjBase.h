#ifndef _NV_OBJ_BASE_H_
#define _NV_OBJ_BASE_H_

#include <extcomp.he>

class NVObjBase
{
public:
    NVObjBase(qobjinst objinst);
    virtual ~NVObjBase();
    qobjinst getInstance() const;

protected:
    qobjinst mObjInst;

};

#endif 
