#ifndef _JSON_WRITER_H
#define _JSON_WRITER_H

#include "writer.h"

#include <extcomp.he>
#include "NVObjBase.h"

class JsonWriter : public NVObjBase
{
public:
   static const qshort objResourceId;

   JsonWriter(qobjinst objinst, tThreadData *);
   JsonWriter(qobjinst objinst, const JsonWriter *srcObj, tThreadData *pThreadData);
   virtual ~JsonWriter();

   static JsonWriter *create(qobjinst objinst, tThreadData *pThreadData);
   static void copy(objCopyInfo *copyInfo, JsonWriter *srcObj, JsonWriter *destObj, tThreadData *pThreadData);
   static qlong returnMethods(EXTCompInfo *pEci);

   void setObject(qobjinst pObjInst, const JsonWriter *srcObj);
   qlong methodCall(tThreadData *pThreadData);

private:
   Json::FastWriter jsonWriter;
   std::string errorMessage;

   void methodWrite(tThreadData *pThreadData);
   void methodGetErrorMessage(tThreadData *);
};

#endif