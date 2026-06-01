#include "JsonValue.h"
#include "JsonWriter.h"

#include <dmconst.he>

const qshort cMethodWrite = 2300;
const qshort cMethodGetErrorMessage = 2301;

ECOparam cJsonWriterMethodsParamsTable[] =
{
   4200, fftNumber, 0, 0
};

ECOmethodEvent cJsonWriterMethodsTable[] =
{
   cMethodWrite,           cMethodWrite,           fftCharacter, 1, &cJsonWriterMethodsParamsTable[0], 0, 0,
   cMethodGetErrorMessage, cMethodGetErrorMessage, fftCharacter, 0, 0,                                 0, 0
};

/*
**
*/
JsonWriter::JsonWriter(qobjinst objinst, tThreadData *pThreadData) : NVObjBase(objinst)
{
}

/*
**
*/
JsonWriter::JsonWriter(qobjinst objinst, const JsonWriter *srcObj, tThreadData *pThreadData) : NVObjBase(objinst)
{
   setObject(objinst, srcObj);
}

/*
**
*/
JsonWriter::~JsonWriter()
{
}

/*
**
*/
JsonWriter *JsonWriter::create(qobjinst objinst, tThreadData *pThreadData)
{
   return new JsonWriter(objinst, pThreadData);
}

/*
**
*/
void JsonWriter::copy(objCopyInfo *copyInfo, JsonWriter *srcObj, JsonWriter *destObj, tThreadData *pThreadData)
{
   if (destObj == nullptr) {
      destObj = new JsonWriter(reinterpret_cast<qobjinst>(copyInfo->mDestinationObject), srcObj, pThreadData);
      ECOinsertNVObject(pThreadData->mEci->mOmnisInstance, copyInfo->mDestinationObject, reinterpret_cast<void *>(destObj));
   }
   else {
      destObj->setObject(reinterpret_cast<qobjinst>(copyInfo->mDestinationObject), srcObj);
   }
}

/*
**
*/
void JsonWriter::setObject(qobjinst pObjInst, const JsonWriter *srcObj)
{
   mObjInst = pObjInst;
};

/*
**
*/
qlong JsonWriter::returnMethods(EXTCompInfo *pEci)
{
   return ECOreturnMethods(gInstLib, pEci, &cJsonWriterMethodsTable[0], sizeof(cJsonWriterMethodsTable) / sizeof(ECOmethodEvent));
}

/*
**
*/
qlong JsonWriter::methodCall(tThreadData *pThreadData)
{
   qshort funcId = static_cast<qshort>(ECOgetId(pThreadData->mEci));
   if (funcId == cMethodGetErrorMessage) {
      methodGetErrorMessage(pThreadData);
      return 0L;
   }

   errorMessage = "";

   switch (funcId) {
      case cMethodWrite:
         methodWrite(pThreadData);
         break;
   }

   return 0L;
}

/*
**
*/
void JsonWriter::methodWrite(tThreadData *pThreadData)
{
   EXTfldval fValRoot;
   std::string output;
   bool erro = false;

   if (getParamVar(pThreadData->mEci, 1, fValRoot) == qtrue) {
      JsonValue *jvRoot = getObjForEXTfldval<JsonValue>(pThreadData, fValRoot);
      if (jvRoot != nullptr) {
         output = jsonWriter.write(jvRoot->getJsonValue());
      }
      else {
         errorMessage = "Error reading object JsonValue.";
         erro = true;
      }
   }
   else {
      errorMessage = "Error obtaining parameter 1.";
      erro = true;
   }

   EXTfldval fValReturn;
   if (erro) {
      fValReturn.setNull(fftCharacter, dpFcharacter);
   }
   else {
      getEXTFldValFromString(fValReturn, output);
   }
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
**
*/
void JsonWriter::methodGetErrorMessage(tThreadData *pThreadData)
{
   EXTfldval valReturn;
   CHRconvFromBytes cConv(reinterpret_cast<qbyte *>(const_cast<char *>(errorMessage.c_str())), static_cast<qlong>(errorMessage.size()));
   valReturn.setChar(cConv.dataPtr(), cConv.len());
   ECOaddParam(pThreadData->mEci, &valReturn);
}
