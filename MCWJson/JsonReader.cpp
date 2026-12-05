#include "JsonValue.h"
#include "JsonReader.h"

#include <dmconst.he>

#include <memory>

const qshort cMethodParse = 2200;
const qshort cMethodGetErrorMessage = 2201;

ECOparam cJsonReaderMethodsParamsTable[] =
{
   4100, fftCharacter, 0, 0,
   4101, fftObject,    0, 0,
   4102, fftBoolean,   0, 0
};

ECOmethodEvent cJsonReaderMethodsTable[] =
{
   cMethodParse,           cMethodParse,           fftObject,    3, &cJsonReaderMethodsParamsTable[0], 0, 0,
   cMethodGetErrorMessage, cMethodGetErrorMessage, fftCharacter, 0, 0,                                 0, 0
};

/*
** Constructor
*/
JsonReader::JsonReader(qobjinst objinst, tThreadData *pThreadData) : NVObjBase(objinst)
{
}

/*
** Copy constructor
*/
JsonReader::JsonReader(qobjinst objinst, const JsonReader *srcObj, tThreadData *pThreadData) : NVObjBase(objinst)
{
   setObject(objinst, srcObj);
}

/*
** Destructor
*/
JsonReader::~JsonReader()
{
}

/*
** Create a new JsonReader object
*/
JsonReader *JsonReader::create(qobjinst objinst, tThreadData *pThreadData)
{
   return new JsonReader(objinst, pThreadData);
}

/*
** Copy the contents of one JsonReader object to another
*/
void JsonReader::copy(objCopyInfo *copyInfo, JsonReader *srcObj, JsonReader *destObj, tThreadData *pThreadData)
{
   if (destObj == nullptr) {
      destObj = new JsonReader(reinterpret_cast<qobjinst>(copyInfo->mDestinationObject), srcObj, pThreadData);
      ECOinsertNVObject(pThreadData->mEci->mOmnisInstance, copyInfo->mDestinationObject, reinterpret_cast<void *>(destObj));
   }
   else {
      destObj->setObject(reinterpret_cast<qobjinst>(copyInfo->mDestinationObject), srcObj);
   }
}

/*
** Set the object instance and copy the contents from another JsonReader object
*/
void JsonReader::setObject(qobjinst pObjInst, const JsonReader *srcObj)
{
   mObjInst = pObjInst;
   errorMessage = srcObj->errorMessage;
};

/*
** Return the methods supported by the JsonReader object
*/
qlong JsonReader::returnMethods(EXTCompInfo *pEci)
{
   return ECOreturnMethods(gInstLib, pEci, &cJsonReaderMethodsTable[0], sizeof(cJsonReaderMethodsTable) / sizeof(ECOmethodEvent));
}

/*
** Call the appropriate method based on the function ID.
*/
qlong JsonReader::methodCall(tThreadData* pThreadData)
{
   qshort funcId = static_cast<qshort>(ECOgetId(pThreadData->mEci));
   if (funcId == cMethodGetErrorMessage) {
      methodGetErrorMessage(pThreadData);
      return 0L;
   }

   errorMessage = "";
   bool retCode = false;

   try {
      switch (funcId) {
         case cMethodParse:
            retCode = methodParse(pThreadData);
            break;
      }
   }
   catch (const std::exception &e) { // jsoncpp reports some errors (e.g. too many nested levels) as exceptions, which must not reach Omnis
      retCode = false;
      errorMessage = e.what();
   }
   catch (...) {
      retCode = false;
      errorMessage = "Unexpected error.";
   }

   EXTfldval valRetCode;
   valRetCode.setBool(retCode ? preBoolTrue : preBoolFalse);
   ECOaddParam(pThreadData->mEci, &valRetCode);
   return 0L;
}

/*
** Parse the JSON document passed in as the first parameter and place the result in the JsonValue object passed in as the second parameter.
** The third parameter is a boolean that indicates whether or not to collect comments from the JSON document (defaults to false if not provided).
*/
bool JsonReader::methodParse(tThreadData* pThreadData)
{
   EXTfldval fValDocument;
   EXTfldval fValComments;
   EXTfldval fValRoot;

   if (getParamVar(pThreadData->mEci, 1, fValDocument) == qfalse) {
      errorMessage = "Error getting parameter 1.";
      return false;
   }

   if (getParamVar(pThreadData->mEci, 2, fValRoot) == qfalse) {
      errorMessage = "Error getting parameter 2.";
      return false;
   }

   bool collectComments;
   if (getParamVar(pThreadData->mEci, 3, fValComments) == qtrue) {
      collectComments = getBoolFromEXTFldVal(fValComments);
   }
   else {
      collectComments = false;
   }

   std::string document = getStringFromEXTFldVal(fValDocument);
   Json::Value root;

   Json::CharReaderBuilder builder;
   builder["collectComments"] = collectComments;
   builder["allowTrailingCommas"] = false; // jsoncpp 0.5, used before, did not accept [1,2,]
   std::unique_ptr<Json::CharReader> reader(builder.newCharReader());

   std::string errors;
   bool success = reader->parse(document.data(), document.data() + document.size(), &root, &errors);
   if (success) {
      if (!root.isArray() && !root.isObject()) {
         errorMessage = "Invalid JSON. Not an array or object.";
         return false;
      }

      JsonValue *jvRoot = getObjForEXTfldval<JsonValue>(pThreadData, fValRoot); // Read parse document into Omnis object
      if (jvRoot == nullptr) {
         errorMessage = "Error in call to getObjForEXTfldval. Could not locate JsonValue object.";
         return false;
      }

      // Set up the shared pointer for the value and send it to the object instance. Also notify Omnis that the parameter changed.
      boost::shared_ptr<Json::Value> ptr(new Json::Value(root));
      jvRoot->setJsonValue(ptr);
      ECOsetParameterChanged(pThreadData->mEci, 2);
   }
   else {
      errorMessage = errors;
   }
   return success;
}

/*
** Return the error message from the last parse attempt (if any)
*/
void JsonReader::methodGetErrorMessage(tThreadData* pThreadData)
{
   EXTfldval valReturn;
   CHRconvFromBytes cConv(reinterpret_cast<qbyte *>(const_cast<char *>(errorMessage.c_str())), static_cast<qlong>(errorMessage.size()));
   valReturn.setChar(cConv.dataPtr(), cConv.len());
   ECOaddParam(pThreadData->mEci, &valReturn);
}
