#ifndef _JSON_READER_H
#define _JSON_READER_H

#include "reader.h"

#include <extcomp.he>
#include "NVObjBase.h"

class JsonReader : public NVObjBase
{
public:
    static const qshort objResourceId;

    JsonReader(qobjinst objinst, tThreadData *);
	JsonReader(qobjinst objinst, const JsonReader *srcObj, tThreadData *pThreadData);
	virtual ~JsonReader();

    static JsonReader *create(qobjinst objinst, tThreadData *pThreadData);
    static void copy(objCopyInfo *copyInfo, JsonReader *srcObj, JsonReader *destObj, tThreadData *pThreadData);
    static qlong returnMethods(EXTCompInfo *pEci);

    void setObject(qobjinst pObjInst, const JsonReader *srcObj);
    qlong methodCall(tThreadData* pThreadData);

private:
	Json::Reader jsonReader;
   std::string errorMessage;

	bool methodParse(tThreadData *);
	void methodGetErrorMessage(tThreadData *);
};

#endif