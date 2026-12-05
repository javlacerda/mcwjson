#ifndef _JSON_VALUE_H
#define _JSON_VALUE_H

#include <extcomp.he>
#include "NVObjBase.h"
#include "OmnisTools.h"

#include <boost/smart_ptr.hpp>

#include <json/json.h>

#include <vector>

typedef unsigned int UInt;

//--------------------------------------------------------------------------------
// One step from a value to one of its children: an array index or an object key
//--------------------------------------------------------------------------------
struct JsonPathStep
{
   bool isIndex;
   Json::UInt index;
   std::string key;
};

typedef std::vector<JsonPathStep> JsonPath;

//--------------------------------------------------------------------------------
const qshort kConstValueTypeStart = 23001;
const qshort kConstValueTypeEnd = 23011;

//--------------------------------------------------------------------------------

class JsonValue : public NVObjBase
{
public:
   static const qshort objResourceId;

   JsonValue(qobjinst objinst, tThreadData *pThreadData);
   JsonValue(qobjinst objinst, const JsonValue *srcObj, tThreadData *pThreadData);
   virtual ~JsonValue();

   static JsonValue *create(qobjinst objinst, tThreadData *pThreadData);
   static void copy(objCopyInfo *copyInfo, JsonValue *srcObj, JsonValue *destObj, tThreadData *pThreadData);
   static qlong returnProperties(EXTCompInfo *pEci);
   static qlong returnMethods(EXTCompInfo *pEci);
   static qlong canAssignProperty(qlong propID);

   void setObject(qobjinst pObjInst, const JsonValue *srcObj);

   Json::Value &getJsonValue();
   void setJsonValue(boost::shared_ptr<Json::Value> newValue);
   void setJsonValue(boost::shared_ptr<Json::Value> newValue, const JsonPath &newPath);

   virtual qlong methodCall(tThreadData *pThreadData);

   virtual qlong getProperty(tThreadData *pThreadData);
   virtual qlong setProperty(tThreadData *pThreadData);

private:
   boost::shared_ptr<Json::Value> document; // Pointer to the root of the document, shared pointer for easy life-time management.
   JsonPath path; // Steps from the root of the document to the current position
   Json::Value *jsonValue; // Current position, resolved from path at the start of each call (never kept across calls)
   Json::Value detached; // Stand-in for the current position when path no longer exists in the document
   std::string errorMessage;
   bool error;

   bool resolvePath(bool create);
   void propertyValueType(EXTfldval &);
   void propertyValueTypeDesc(EXTfldval &);

   void getPropertyContents(EXTfldval &, tThreadData *pThreadData);

   // Wrapped Methods
   // Initialization
   void methodConstruct(tThreadData *pThreadData);
   void methodInitialize(tThreadData *pThreadData);

   // Type Detection
   void methodIsNull(tThreadData *pThreadData);
   void methodIsBool(tThreadData *pThreadData);
   void methodIsInt(tThreadData *pThreadData);
   void methodIsUInt(tThreadData *pThreadData);
   void methodIsIntegral(tThreadData *pThreadData);
   void methodIsDouble(tThreadData *pThreadData);
   void methodIsNumeric(tThreadData *pThreadData);
   void methodIsString(tThreadData *pThreadData);
   void methodIsDate(tThreadData *pThreadData);
   void methodIsDateTime(tThreadData *pThreadData);
   void methodIsTime(tThreadData *pThreadData);
   void methodIsArray(tThreadData *pThreadData);
   void methodIsObject(tThreadData *pThreadData);

   // Retrieval
   void methodGet(tThreadData *pThreadData);
   void methodCopy(tThreadData *pThreadData);
   void methodRoot(tThreadData *pThreadData);

   // Array
   void methodSize(tThreadData *pThreadData);
   void methodEmpty(tThreadData *pThreadData);
   void methodClear(tThreadData *pThreadData);
   void methodIsValidIndex(tThreadData *pThreadData);
   void methodArrayToValue(tThreadData *pThreadData);

   // Object
   void methodIsMember(tThreadData *pThreadData);
   void methodGetMemberNames(tThreadData *pThreadData);

   // Assignment
   void methodSet(tThreadData *pThreadData);

   // Removal
   void methodDelete(tThreadData *pThreadData);

   // List-Value
   void methodValueToList(tThreadData *pThreadData);
   void methodListToValue(tThreadData *pThreadData);

   // Row-Value
   void methodRowToValue(tThreadData *pThreadData);

   // EXTfldval conversions
   void getEXTfldvalForValue(tThreadData *pThreadData, EXTfldval &retVal, UInt indexValue);
   void getEXTfldvalForValue(tThreadData *pThreadData, EXTfldval &retVal, std::string keyValue);
   void getEXTfldvalForValue(tThreadData *pThreadData, EXTfldval &retVal, const JsonPathStep &step);

   void setValueFromEXTfldval(tThreadData *pThreadData, EXTfldval &);
   void setValueFromParameter(tThreadData *pThreadData, qshort paramNumber);

   // List conversions
   void getValueFromEXTFldVal(tThreadData *pThreadData, EXTfldval &fVal, Json::Value &val, std::string label);
   void getEXTFldValFromValue(tThreadData *pThreadData, EXTfldval &fVal, Json::Value *val);
   qshort addColForValue(EXTqlist *list, Json::Value *val, str255 &colName);
   EXTqlist *getListForColumn(EXTqlist *list, qlong row, qshort col, EXTfldval &colVal);
   bool writeValueToList(tThreadData *pThreadData, EXTqlist *list, Json::Value *parent, Json::Value *val, qlong row, qshort col, const char *parentName = 0);

   void methodGetErrorMessage(tThreadData *pThreadData);
   void methodGetError(tThreadData *pThreadData);
};

#endif