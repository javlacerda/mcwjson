#include "MCWJson.h"
#include "JsonValue.h"

#include <string>
#include <map>

const qshort cPropertyValueType = 3100;
const qshort cPropertyValueTypeDesc = 3101;
const qshort cPropertyContents = 3102;

const qshort cMethodConstruct = 2100;
const qshort cMethodInitialize = 2101;
const qshort cMethodIsNull = 2102;
const qshort cMethodIsBool = 2103;
const qshort cMethodIsInt = 2104;
const qshort cMethodIsUInt = 2105;
const qshort cMethodIsIntegral = 2106;
const qshort cMethodIsDouble = 2107;
const qshort cMethodIsNumeric = 2108;
const qshort cMethodIsString = 2109;
const qshort cMethodIsArray = 2110;
const qshort cMethodIsObject = 2111;
const qshort cMethodGet = 2112;
const qshort cMethodSize = 2113;
const qshort cMethodEmpty = 2114;
const qshort cMethodClear = 2115;
const qshort cMethodIsValidIndex = 2116;
const qshort cMethodIsMember = 2117;
const qshort cMethodGetMemberNames = 2118;
const qshort cMethodCopy = 2119;
const qshort cMethodRoot = 2120;
const qshort cMethodSet = 2121;
const qshort cMethodValueToList = 2122;
const qshort cMethodListToValue = 2123;
const qshort cMethodDelete = 2124;
const qshort cMethodRowToValue = 2125;
const qshort cMethodArrayToValue = 2126;
const qshort cMethodIsDate = 2127;
const qshort cMethodIsDateTime = 2128;
const qshort cMethodIsTime = 2129;
const qshort cMethodGetErrorMessage = 2130;
const qshort cMethodGetError = 2131;

ECOparam cJsonValueMethodsParamsTable[] =
{
    4000, fftCharacter, 0, 0,
    4001, fftCharacter, 0, 0,
    4002, fftCharacter, 0, 0,
    4003, fftObject,    EXTD_FLAG_PARAMOPT, 0,
    4004, fftInteger,   0, 0,
    4005, fftCharacter, 0, 0,
    4006, fftList,      0, 0, // $listToValue
    4007, fftCharacter, 0, 0, // $delete
    4008, fftRow,       0, 0  // $rowToValue
};

ECOmethodEvent cJsonValueMethodsTable[] =
{
    cMethodConstruct,       cMethodConstruct,       fftCharacter, 1, &cJsonValueMethodsParamsTable[0], 0, 0,
    cMethodInitialize,      cMethodInitialize,      fftCharacter, 1, &cJsonValueMethodsParamsTable[1], 0, 0,
    cMethodIsNull,          cMethodIsNull,          fftBoolean,   0, 0, 0, 0,
    cMethodIsBool,          cMethodIsBool,          fftBoolean,   0, 0, 0, 0,
    cMethodIsInt,           cMethodIsInt,           fftBoolean,   0, 0, 0, 0,
    cMethodIsUInt,          cMethodIsUInt,          fftBoolean,   0, 0, 0, 0,
    cMethodIsIntegral,      cMethodIsIntegral,      fftBoolean,   0, 0, 0, 0,
    cMethodIsDouble,        cMethodIsDouble,        fftBoolean,   0, 0, 0, 0,
    cMethodIsNumeric,       cMethodIsNumeric,       fftBoolean,   0, 0, 0, 0,
    cMethodIsString,        cMethodIsString,        fftBoolean,   0, 0, 0, 0,
    cMethodIsArray,         cMethodIsArray,         fftBoolean,   0, 0, 0, 0,
    cMethodIsObject,        cMethodIsObject,        fftBoolean,   0, 0, 0, 0,
    cMethodGet,             cMethodGet,             fftObject,    2, &cJsonValueMethodsParamsTable[2], 0, 0,
    cMethodSize,            cMethodSize,            fftInteger,   0, 0, 0, 0,
    cMethodEmpty,           cMethodEmpty,           fftBoolean,   0, 0, 0, 0,
    cMethodClear,           cMethodClear,           fftNone,      0, 0, 0, 0,
    cMethodIsValidIndex,    cMethodIsValidIndex,    fftBoolean,   1, &cJsonValueMethodsParamsTable[4], 0, 0,
    cMethodIsMember,        cMethodIsMember,        fftBoolean,   1, &cJsonValueMethodsParamsTable[5], 0, 0,
    cMethodGetMemberNames,  cMethodGetMemberNames,  fftList,      0, 0, 0, 0,
    cMethodCopy,            cMethodCopy,            fftObject,    0, 0, 0, 0,
    cMethodRoot,            cMethodRoot,            fftObject,    0, 0, 0, 0,
    cMethodSet,             cMethodSet,             fftNone,      0, 0, 0, 0,
    cMethodValueToList,     cMethodValueToList,     fftList,      0, 0, 0, 0,
    cMethodListToValue,     cMethodListToValue,     fftNone,      1, &cJsonValueMethodsParamsTable[6], 0, 0,
    cMethodDelete,          cMethodDelete,          fftObject,    1, &cJsonValueMethodsParamsTable[7], 0, 0,
    cMethodRowToValue,      cMethodRowToValue,      fftNone,      1, &cJsonValueMethodsParamsTable[8], 0, 0,
    cMethodArrayToValue,    cMethodArrayToValue,    fftNone,      1, &cJsonValueMethodsParamsTable[6], 0, 0,
    cMethodIsDate,          cMethodIsDate,          fftBoolean,   0, 0, 0, 0,
    cMethodIsDateTime,      cMethodIsDateTime,      fftBoolean,   0, 0, 0, 0,
    cMethodIsTime,          cMethodIsTime,          fftBoolean,   0, 0, 0, 0,
    cMethodGetErrorMessage, cMethodGetErrorMessage, fftCharacter, 0, 0, 0, 0,
    cMethodGetError,        cMethodGetError,        fftBoolean,   0, 0, 0, 0
};

ECOproperty cJsonValuePropertyTable[] =
{
    cPropertyValueType,     cPropertyValueType,     fftInteger,   EXTD_FLAG_PROPCUSTOM | EXTD_FLAG_EXTCONSTANT, 0, kConstValueTypeStart, kConstValueTypeEnd,
    cPropertyValueTypeDesc, cPropertyValueTypeDesc, fftCharacter, EXTD_FLAG_PROPCUSTOM, 0, 0, 0,
    cPropertyContents,      cPropertyContents,      fftCharacter, EXTD_FLAG_PROPCUSTOM, 0, 0, 0
};

/*
** Returns true if an integral Json::Value fits in an Omnis 32 bit Integer
*/
static bool fitsInOmnisInt(const Json::Value &val)
{
   if (val.type() == Json::intValue)
      return val.isInt();
   if (val.type() == Json::uintValue)
      return val.asUInt64() <= static_cast<Json::UInt64>(Json::Value::maxInt);
   return true;
}

/*
** Set an EXTfldval from an integral Json::Value, using an Omnis 64 bit Integer when the value does not fit in 32 bits.
** Unsigned values above the Int64 range can only be represented as a Number.
*/
static void getEXTFldValFromIntegral(EXTfldval &fVal, const Json::Value &val)
{
   if (fitsInOmnisInt(val))
      getEXTFldValFromInt(fVal, val.asInt());
   else if (val.type() == Json::intValue || val.asUInt64() <= static_cast<Json::UInt64>(Json::Value::maxInt64))
      getEXTFldValFromInt64(fVal, val.asInt64());
   else
      getEXTFldValFromDouble(fVal, val.asDouble());
}

/*
** Get a Json::Value from an Omnis Integer (32 or 64 bit)
*/
static Json::Value getJsonIntFromEXTFldVal(EXTfldval &fVal)
{
   return Json::Value(static_cast<Json::Int64>(getInt64FromEXTFldVal(fVal)));
}

/*
** The functions below keep the behaviour MCWJson had with the embedded jsoncpp 0.5, where some checks differ from jsoncpp 1.9:
** - a null value counts as an empty array and as an empty object (needed to build documents with $get on an empty value);
** - $isDouble is true only for real numbers and $isIntegral/$isNumeric also include booleans;
** - jsoncpp 0.5 read 2147483648 to 4294967295 as unsigned (uintValue), jsoncpp 1.9 reads them as intValue.
*/
static bool isArrayOrNull(const Json::Value &val)
{
   return val.isNull() || val.isArray();
}

static bool isObjectOrNull(const Json::Value &val)
{
   return val.isNull() || val.isObject();
}

static bool isIntegralType(const Json::Value &val)
{
   return val.type() == Json::intValue || val.type() == Json::uintValue;
}

static bool isIntValue(const Json::Value &val)
{
   return isIntegralType(val) && fitsInOmnisInt(val);
}

static bool isUIntValue(const Json::Value &val)
{
   return isIntegralType(val) && !fitsInOmnisInt(val) && val.isUInt();
}

static Json::ValueType getValueType(const Json::Value &val)
{
   return isUIntValue(val) ? Json::uintValue : val.type();
}

/*
**
*/
JsonValue::JsonValue(qobjinst objinst, tThreadData *pThreadData) : NVObjBase(objinst), document(new Json::Value()), error(false)
{
   jsonValue = document.get();
   methodInitialize(pThreadData);
}

/*
**
*/
JsonValue::JsonValue(qobjinst objinst, const JsonValue *srcObj, tThreadData *pThreadData) : NVObjBase(objinst), jsonValue(nullptr), error(false)
{
   setObject(objinst, srcObj);
   methodInitialize(pThreadData);
}

/*
**
*/
JsonValue::~JsonValue()
{
}

/*
**
*/
JsonValue *JsonValue::create(qobjinst objinst, tThreadData *pThreadData)
{
   return new JsonValue(objinst, pThreadData);
}

/*
**
*/
void JsonValue::copy(objCopyInfo *copyInfo, JsonValue *srcObj, JsonValue *destObj, tThreadData *pThreadData)
{
   if (destObj == nullptr) {
      destObj = new JsonValue(reinterpret_cast<qobjinst>(copyInfo->mDestinationObject), srcObj, pThreadData);
      ECOinsertNVObject(pThreadData->mEci->mOmnisInstance, copyInfo->mDestinationObject, reinterpret_cast<void *>(destObj));
   }
   else {
      destObj->setObject(reinterpret_cast<qobjinst>(copyInfo->mDestinationObject), srcObj);
   }
}

/*
**
*/
void JsonValue::setObject(qobjinst pObjInst, const JsonValue *srcObj)
{
   mObjInst = pObjInst;
   document = srcObj->document;
   path = srcObj->path;
   resolvePath(false);
};

/*
**
*/
qlong JsonValue::returnProperties(EXTCompInfo *pEci)
{
   return ECOreturnProperties(gInstLib, pEci, &cJsonValuePropertyTable[0], sizeof(cJsonValuePropertyTable) / sizeof(ECOproperty));
}

/*
**
*/
qlong JsonValue::returnMethods(EXTCompInfo *pEci)
{
   return ECOreturnMethods(gInstLib, pEci, &cJsonValueMethodsTable[0], sizeof(cJsonValueMethodsTable) / sizeof(ECOmethodEvent));
}

/*
**
*/
qlong JsonValue::canAssignProperty(qlong propID)
{
   switch (propID) {
      case cPropertyValueType:
         return qfalse;
      case cPropertyValueTypeDesc:
         return qfalse;
      case cPropertyContents:
         return qfalse;
      default:
         return qfalse;
   }
}

/*
** Get the internal Json::Value
*/
Json::Value &JsonValue::getJsonValue()
{
   resolvePath(false);
   return *jsonValue;
}

/*
** Set the internal Json::Value to the root of a document
*/
void JsonValue::setJsonValue(boost::shared_ptr<Json::Value> v)
{
   document = v;
   path.clear();
   jsonValue = document.get();
}

/*
** Set the internal Json::Value to a position inside a document
*/
void JsonValue::setJsonValue(boost::shared_ptr<Json::Value> v, const JsonPath &newPath)
{
   document = v;
   path = newPath;
   resolvePath(false);
}

/*
** Point jsonValue at the current position by walking path from the root of the document.
** The position is never kept as a pointer between calls, since any change to the document (by this object or another
** one sharing it) can free the memory it points to.
** With create, missing members/elements are created (as $get does), as long as each parent is null or of the right type.
** Returns false, with jsonValue pointing to a detached null value, if the position no longer exists.
*/
bool JsonValue::resolvePath(bool create)
{
   Json::Value *current = document.get();

   for (const JsonPathStep &step : path) {
      bool exists;
      bool rightType;
      if (step.isIndex) {
         exists = current->isArray() && step.index < current->size();
         rightType = current->isNull() || current->isArray();
      }
      else {
         exists = current->isObject() && current->isMember(step.key);
         rightType = current->isNull() || current->isObject();
      }

      if (!exists && !(create && rightType)) {
         detached = Json::Value();
         jsonValue = &detached;
         return false;
      }

      if (step.isIndex)
         current = &(*current)[step.index];
      else
         current = &(*current)[step.key];
   }

   jsonValue = current;
   return true;
}

/*
**
*/
qlong JsonValue::methodCall(tThreadData* pThreadData)
{
   qlong funcId = ECOgetId(pThreadData->mEci);
   if (funcId == cMethodGetErrorMessage) {
      methodGetErrorMessage(pThreadData);
      return 0L;
   }
   else if (funcId == cMethodGetError) {
      methodGetError(pThreadData);
      return 0L;
   }

   error = false;
   errorMessage = "";

   try {
      // Methods that change the value may (re)create the current position, as $get does
      bool changesValue = funcId == cMethodConstruct || funcId == cMethodInitialize || funcId == cMethodSet || funcId == cMethodClear
                          || funcId == cMethodListToValue || funcId == cMethodArrayToValue || funcId == cMethodRowToValue;
      if (!resolvePath(changesValue)) {
         error = true;
         errorMessage = "The value no longer exists in the document.";
      }

      switch (funcId) {
         case cMethodConstruct:
            methodConstruct(pThreadData);
            break;
         case cMethodInitialize:
            methodInitialize(pThreadData);
            break;
         case cMethodIsNull:
            methodIsNull(pThreadData);
            break;
         case cMethodIsBool:
            methodIsBool(pThreadData);
            break;
         case cMethodIsInt:
            methodIsInt(pThreadData);
            break;
         case cMethodIsUInt:
            methodIsUInt(pThreadData);
            break;
         case cMethodIsIntegral:
            methodIsIntegral(pThreadData);
            break;
         case cMethodIsDouble:
            methodIsDouble(pThreadData);
            break;
         case cMethodIsNumeric:
            methodIsNumeric(pThreadData);
            break;
         case cMethodIsString:
            methodIsString(pThreadData);
            break;
         case cMethodIsArray:
            methodIsArray(pThreadData);
            break;
         case cMethodIsObject:
            methodIsObject(pThreadData);
            break;
         case cMethodGet:
            methodGet(pThreadData);
            break;
         case cMethodSize:
            methodSize(pThreadData);
            break;
         case cMethodEmpty:
            methodEmpty(pThreadData);
            break;
         case cMethodClear:
            methodClear(pThreadData);
            break;
         case cMethodIsValidIndex:
            methodIsValidIndex(pThreadData);
            break;
         case cMethodIsMember:
            methodIsMember(pThreadData);
            break;
         case cMethodGetMemberNames:
            methodGetMemberNames(pThreadData);
            break;
         case cMethodCopy:
            methodCopy(pThreadData);
            break;
         case cMethodRoot:
            methodRoot(pThreadData);
            break;
         case cMethodSet:
            methodSet(pThreadData);
            break;
         case cMethodValueToList:
            methodValueToList(pThreadData);
            break;
         case cMethodListToValue:
            methodListToValue(pThreadData);
            break;
         case cMethodDelete:
            methodDelete(pThreadData);
            break;
         case cMethodRowToValue:
            methodRowToValue(pThreadData);
            break;
         case cMethodArrayToValue:
            methodArrayToValue(pThreadData);
            break;
         case cMethodIsDate:
            methodIsDate(pThreadData);
            break;
         case cMethodIsDateTime:
            methodIsDateTime(pThreadData);
            break;
         case cMethodIsTime:
            methodIsTime(pThreadData);
            break;
      }
   }
   catch (const std::exception &e) { // jsoncpp reports errors (e.g. resize on an object) as exceptions, which must not reach Omnis
      error = true;
      errorMessage = e.what();
   }
   catch (...) {
      error = true;
      errorMessage = "Unexpected error.";
   }

   return 0L;
}

/*
** Method to retrieve a property of the object
*/
qlong JsonValue::getProperty(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   qlong propID = ECOgetId(pThreadData->mEci);

   resolvePath(false);

   try {
      switch (propID) {
         case cPropertyValueType:
            propertyValueType(fValReturn); // Put property into return value
            break;
         case cPropertyValueTypeDesc:
            propertyValueTypeDesc(fValReturn); // Put property into return value
            break;
         case cPropertyContents:
            getPropertyContents(fValReturn, pThreadData); // Put property into return value
            break;
      }
   }
   catch (const std::exception &e) {
      error = true;
      errorMessage = e.what();
   }
   catch (...) {
      error = true;
      errorMessage = "Unexpected error.";
   }

   ECOaddParam(pThreadData->mEci, &fValReturn); // Return to caller
   return 1L;
}

/*
** Method to set a property of the object
*/
qlong JsonValue::setProperty(tThreadData *pThreadData)
{
   EXTfldval fVal;
   if (getParamVar(pThreadData->mEci, 1, fVal) == qfalse)
      return qfalse;

   // Assign to the appropriate property
   qlong propID = ECOgetId(pThreadData->mEci);
   switch (propID) {
      case cPropertyValueType: // Value type is not an assignable property
         return qfalse;
      case cPropertyValueTypeDesc: // Value type description is not an assignable property
         return qfalse;
      case cPropertyContents: // Value type description is not an assignable property
         return qfalse;
      default:
         return qfalse;
   }
}

/*
**
*/
void JsonValue::propertyValueType(EXTfldval &retVal)
{
   switch (getValueType(*jsonValue)) {
      case Json::nullValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 0);
         break;
      case Json::intValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 1);
         break;
      case Json::uintValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 2);
         break;
      case Json::realValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 3);
         break;
      case Json::stringValue:
         // String can be a string or a date
         switch (isISO8601Date(jsonValue->asString())) {
            case kISODateTime:
               retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 8);
               break;
            case kISODate:
               retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 9);
               break;
            case kISOTime:
               retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 10);
               break;
            default:
               retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 4);
               break;
         }
         break;
      case Json::booleanValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 5);
         break;
      case Json::arrayValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 6);
         break;
      case Json::objectValue:
         retVal.setConstant(kConstValueTypeStart, kConstValueTypeEnd, 7);
         break;
      default:
         break;
   }
}

/*
** Returns the text version of the constant name
*/
void JsonValue::propertyValueTypeDesc(EXTfldval &retVal)
{
   switch (getValueType(*jsonValue)) {
      case Json::nullValue:
         getEXTFldValFromString(retVal, "kJSONNullValueType");
         break;
      case Json::intValue:
         getEXTFldValFromString(retVal, "kJSONIntValueType");
         break;
      case Json::uintValue:
         getEXTFldValFromString(retVal, "kJSONUIntValueType");
         break;
      case Json::realValue:
         getEXTFldValFromString(retVal, "kJSONRealValueType");
         break;
      case Json::stringValue:
         // String can be a string or a date
         switch (isISO8601Date(jsonValue->asString())) {
            case kISODateTime:
               getEXTFldValFromString(retVal, "kJSONDateTimeValueType");
               break;
            case kISODate:
               getEXTFldValFromString(retVal, "kJSONDateValueType");
               break;
            case kISOTime:
               getEXTFldValFromString(retVal, "kJSONTimeValueType");
               break;
            default:
               getEXTFldValFromString(retVal, "kJSONStringValueType");
               break;
         }
         break;
      case Json::booleanValue:
         getEXTFldValFromString(retVal, "kJSONBooleanValueType");
         break;
      case Json::arrayValue:
         getEXTFldValFromString(retVal, "kJSONArrayValueType");
         break;
      case Json::objectValue:
         getEXTFldValFromString(retVal, "kJSONObjectValueType");
         break;
      default:
         break;
   }
}

/*
** Return the contents of this value to the caller
*/
void JsonValue::getPropertyContents(EXTfldval &retVal, tThreadData* pThreadData)
{
   switch (jsonValue->type()) {
      case Json::nullValue:
         retVal.setNull(fftCharacter, dpFcharacter);
         break;
      case Json::intValue:
      case Json::uintValue:
         getEXTFldValFromIntegral(retVal, *jsonValue);
         break;
      case Json::realValue:
         getEXTFldValFromDouble(retVal, jsonValue->asDouble());
         break;
      case Json::stringValue:
         // String can be a string or a date
         if (isISO8601Date(jsonValue->asString())) {
            getEXTfldvalFromISO8601DateString(retVal, jsonValue->asString());
         }
         else {
            getEXTFldValFromString(retVal, jsonValue->asString());
         }
         break;
      case Json::booleanValue:
         getEXTFldValFromBool(retVal, jsonValue->asBool());
         break;
      case Json::arrayValue:
         getEXTFldValFromString(retVal, "<JSON Array>");
         break;
      case Json::objectValue:
         getEXTFldValFromString(retVal, "<JSON Object>");
         break;
      default:
         break;
   }
}

/*
**
*/
void JsonValue::getEXTfldvalForValue(tThreadData *pThreadData, EXTfldval &retVal, UInt indexValue)
{
   JsonPathStep step;
   step.isIndex = true;
   step.index = indexValue;
   getEXTfldvalForValue(pThreadData, retVal, step);
}

/*
**
*/
void JsonValue::getEXTfldvalForValue(tThreadData *pThreadData, EXTfldval &retVal, std::string keyValue)
{
   JsonPathStep step;
   step.isIndex = false;
   step.index = 0;
   step.key = keyValue;
   getEXTfldvalForValue(pThreadData, retVal, step);
}

/*
** Return a new JsonValue for a child of the current position. The child shares the document and keeps its own path.
** Like jsoncpp's operator[], a missing child is created as null.
*/
void JsonValue::getEXTfldvalForValue(tThreadData *pThreadData, EXTfldval &retVal, const JsonPathStep &step)
{
   if (step.isIndex)
      (*jsonValue)[step.index];
   else
      (*jsonValue)[step.key];

   JsonValue *newObj = createNVObj<JsonValue>(pThreadData);
   if (newObj == nullptr) {
      error = true;
      errorMessage = "Error creating JsonValue object.";
      return;
   }

   JsonPath childPath = path;
   childPath.push_back(step);
   newObj->setJsonValue(document, childPath);

   retVal.setObjInst(newObj->getInstance(), qtrue);
}

/*
** Helper method to initialize the jsonValue to a new value.
*/
void JsonValue::setValueFromEXTfldval(tThreadData* pThreadData, EXTfldval &fVal)
{
   ffttype valType;
   fVal.getType(valType);

   if (valType == fftCharacter) {
      *jsonValue = getStringFromEXTFldVal(fVal);
   }
   else if (valType == fftInteger) {
      *jsonValue = getJsonIntFromEXTFldVal(fVal);
   }
   else if (valType == fftNumber) {
      // TODO (Lacerda): Handle subtypes for numbers if needed, but for now just get as double since jsoncpp uses double for all real numbers
      *jsonValue = getDoubleFromEXTFldVal(fVal);
   }
   else if (valType == fftBoolean) {
      *jsonValue = getBoolFromEXTFldVal(fVal);
   }
   else if (valType == fftDate) {
      *jsonValue = getISO8601DateStringFromEXTFldVal(fVal);
   }
   else if (valType == fftObject) {
      JsonValue *assignObj = getObjForEXTfldval<JsonValue>(pThreadData, fVal);
      if (assignObj) {
         *jsonValue = assignObj->getJsonValue();
      }
   }
   // TODO (Lacerda): Add else for other types ro generates an error for unsupported types
}

/*
** Helper method to initialize the jsonValue to a new value.
*/
void JsonValue::setValueFromParameter(tThreadData *pThreadData, qshort paramNumber)
{
   EXTParamInfo *param = ECOfindParamNum(pThreadData->mEci, paramNumber);
   if (param) {
      EXTfldval fVal;
      fVal.setFldVal(reinterpret_cast<qfldval>(param->mData));
      setValueFromEXTfldval(pThreadData, fVal);
   }
}

/*
** Construct method
*/
void JsonValue::methodConstruct(tThreadData *pThreadData)
{
   methodInitialize(pThreadData);
}

/*
** Initialize method
*/
void JsonValue::methodInitialize(tThreadData *pThreadData)
{
   setValueFromParameter(pThreadData, 1);
}

/*
** Status methods
*/
void JsonValue::methodIsNull(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isNull());
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsBool(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isBool());
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsInt(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, isIntValue(*jsonValue));
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsUInt(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, isUIntValue(*jsonValue));
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsIntegral(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, isIntegralType(*jsonValue) || jsonValue->isBool());
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsDouble(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->type() == Json::realValue);
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsNumeric(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, isIntegralType(*jsonValue) || jsonValue->isBool() || jsonValue->type() == Json::realValue);
   ECOaddParam(pThreadData->mEci, &fValReturn); // Return to caller
}

void JsonValue::methodIsString(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isString());
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsDate(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isString() && isISO8601Date(jsonValue->asString()) == kISODate);
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsDateTime(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isString() && isISO8601Date(jsonValue->asString()) == kISODateTime);
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsTime(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isString() && isISO8601Date(jsonValue->asString()) == kISOTime);
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsArray(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, isArrayOrNull(*jsonValue));
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

void JsonValue::methodIsObject(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, isObjectOrNull(*jsonValue));
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
** JsonValue retrieval.
** This implements the operator[] and $get() methods for Json::Value since there are no operators in Omnis.
** Call with $get('Settings') for settings key in object or $get(0) for an array
*/
void JsonValue::methodGet(tThreadData *pThreadData)
{
   EXTfldval keyVal;
   EXTfldval defVal;
   EXTfldval retVal;

   if (getParamVar(pThreadData->mEci, 1, keyVal) == qfalse) {
      error = true;
      errorMessage = "Error getting parameter 1";
      return;
   }

   std::string keyValue;
   UInt indexValue;
   ffttype valType;
   keyVal.getType(valType);

   if (valType == fftInteger) {
      if (isArrayOrNull(*jsonValue)) {
         indexValue = static_cast<UInt>(keyVal.getLong());
         getEXTfldvalForValue(pThreadData, retVal, indexValue);
      }
   }
   else if (valType == fftCharacter) {
      if (isObjectOrNull(*jsonValue)) {
         keyValue = getStringFromEXTFldVal(keyVal);
         getEXTfldvalForValue(pThreadData, retVal, keyValue);
      }
   }

   ECOaddParam(pThreadData->mEci, &retVal);
}

/*
** Create a copy of the pointer at the current position.  This copied pointer is trimmed above the current position.
*/
void JsonValue::methodCopy(tThreadData *pThreadData)
{
   boost::shared_ptr<Json::Value> copyValue(new Json::Value(*jsonValue));

   JsonValue *newObj = createNVObj<JsonValue>(pThreadData);
   newObj->setJsonValue(copyValue);

   EXTfldval retVal;
   retVal.setObjInst(newObj->getInstance(), qtrue);
   ECOaddParam(pThreadData->mEci, &retVal);
}

/*
** Get a pointer to the root of the current object
*/
void JsonValue::methodRoot(tThreadData *pThreadData)
{
   JsonValue *newObj = createNVObj<JsonValue>(pThreadData);
   newObj->setJsonValue(document);

   EXTfldval retVal;
   retVal.setObjInst(newObj->getInstance(), qtrue);
   ECOaddParam(pThreadData->mEci, &retVal);
}

/*
** Return size
*/
void JsonValue::methodSize(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromInt(fValReturn, jsonValue->size());
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
** Returns true if Value object empty
*/
void JsonValue::methodEmpty(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->empty());
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
** Clears the contents of the Value object
*/
void JsonValue::methodClear(tThreadData *pThreadData)
{
   jsonValue->clear();
}

/*
** Returns true if the index is in the array
*/
void JsonValue::methodIsValidIndex(tThreadData *pThreadData)
{
   EXTfldval indexVal;

   if (getParamVar(pThreadData->mEci, 1, indexVal) == qfalse) {
      error = true;
      errorMessage = "Error getting parameter 1";
      return;
   }

   int index = getIntFromEXTFldVal(indexVal);

   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isValidIndex(index));
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
** Return true if key (param 1) is in the object
*/
void JsonValue::methodIsMember(tThreadData *pThreadData)
{
   EXTfldval keyVal;

   if (getParamVar(pThreadData->mEci, 1, keyVal) == qfalse) {
      error = true;
      errorMessage = "Error getting parameter 1";
      return;
   }

   std::string key = getStringFromEXTFldVal(keyVal);

   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, jsonValue->isMember(key));
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
** Return list of values in object
*/
void JsonValue::methodGetMemberNames(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   EXTfldval fValMember;
   EXTfldval fValColName;

   EXTqlist *retList = new EXTqlist(listVlen);

   getEXTFldValFromString(fValColName, "Member");
   str255 colName; fValColName.getChar(colName, qtrue);
   retList->addCol(fftCharacter, dpFcharacter, 10000000, &colName);

   // Ensure that the Json::Value is an Object (since those are the only one's with member names)
   if (!(isObjectOrNull(*jsonValue))) {
      fValReturn.setList(retList, qtrue, qfalse);
      ECOaddParam(pThreadData->mEci, &fValReturn);
      return;
   }

   Json::Value::Members memberNames = jsonValue->getMemberNames();

   // Loop the member names to create the list
   std::string rowMember;
   for (qlong lineNumber = 0; lineNumber < static_cast<qlong>(memberNames.size()); lineNumber++) {
      retList->insertRow(0);
      //retList->setCurRow( lineNumber+1 );
      retList->getColValRef(lineNumber + 1, 1, fValMember, qtrue);

      // Retrieve member name and place it in the list
      rowMember = memberNames[lineNumber];
      getEXTFldValFromString(fValMember, rowMember);
   }

   fValReturn.setList(retList, qtrue, qfalse);
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

/*
** This method sets the value for the current position to the first parameter
*/
void JsonValue::methodSet(tThreadData *pThreadData)
{
   EXTfldval fVal;
   if (getParamVar(pThreadData->mEci, 1, fVal) == qfalse) {
      error = true;
      errorMessage = "Error getting parameter 1";
      return;
   }

   setValueFromEXTfldval(pThreadData, fVal);
}

/*
** This method removes the key given in the first parameter
*/
void JsonValue::methodDelete(tThreadData *pThreadData)
{
   EXTfldval fVal;
   EXTfldval retVal;

   if (getParamVar(pThreadData->mEci, 1, fVal) == qfalse) {
      error = true;
      errorMessage = "Error getting parameter 1";
      return;
   }

   if (!isObjectOrNull(*jsonValue))
      return;

   Json::Value old;
   if (jsonValue->removeMember(getStringFromEXTFldVal(fVal), &old) && !old.isNull()) {
      // The removed value is no longer part of this document, so it becomes the root of a document of its own
      JsonValue *newObj = createNVObj<JsonValue>(pThreadData);
      if (newObj == nullptr) {
         error = true;
         errorMessage = "Error creating JsonValue object.";
         return;
      }
      boost::shared_ptr<Json::Value> removed(new Json::Value());
      removed->swap(old);
      newObj->setJsonValue(removed);
      retVal.setObjInst(newObj->getInstance(), qtrue);
   }

   ECOaddParam(pThreadData->mEci, &retVal);
}

/*
** Convert the current value object into a list
*/
void JsonValue::methodValueToList(tThreadData *pThreadData)
{
   if (!(isObjectOrNull(*jsonValue) || isArrayOrNull(*jsonValue))) {
      error = true;
      errorMessage = "Value is not an object or an array.  Can only convert single objects or arrays of objects to a list.";
      return;
   }

   EXTfldval retVal;
   EXTqlist *retList = new EXTqlist(listVlen);

   if (writeValueToList(pThreadData, retList, 0, jsonValue, 0, 0)) {
      retVal.setList(retList, qtrue);
      ECOaddParam(pThreadData->mEci, &retVal);
   }
   else {
      delete retList; // DEV NOTE: writeValueToList will write extra error text
   }
}

/*
** Convert a list into the current value object
*/
void JsonValue::methodListToValue(tThreadData *pThreadData)
{
   EXTqlist inList;
   if (getParamList(pThreadData, 1, inList) == qfalse) {
      error = true;
      errorMessage = "Invalid parameter 1. It must be a list.";
      return;
   }

   EXTfldval colVal, colValName;
   str255 colName;
   Json::Value obj;

   // Resize array to correct number of elements (since we know what it is)
   jsonValue->resize(Json::UInt(inList.rowCnt()));

   // Loop all rows and all columns and create a Json::Value.  Each row is 1 line in an array and each column is part of an object.
   for (qlong row = 1; row <= inList.rowCnt(); ++row) {
      // Create new object for each row
      obj = Json::Value();

      for (qshort col = 1; col <= inList.colCnt(); ++col) {
         inList.getColValRef(row, col, colVal, qfalse);

         inList.getCol(col, colName);
         colValName.setChar(colName);

         // Must ignore binary and picture data since it is not support by JSON
         if (!(getType(colVal).valType == fftBinary || getType(colVal).valType == fftPicture)) {

            // Also ignore lists for the time being
            if (getType(colVal).valType != fftList) {
               getValueFromEXTFldVal(pThreadData, colVal, obj, getStringFromEXTFldVal(colValName));
            }
         }
      }

      (*jsonValue)[Json::UInt(row - 1)] = obj;
   }
}

/*
** Convert an array (list with a single column)
*/
void JsonValue::methodArrayToValue(tThreadData *pThreadData)
{
   EXTqlist inList;
   if (getParamList(pThreadData, 1, inList) == qfalse) {
      error = true;
      errorMessage = "Invalid parameter 1. It must be a list.";
      return;
   }

   if (inList.colCnt() != 1) {
      error = true;
      errorMessage = "Invalid parameter 1. The list can only have one column.";
      return;
   }

   EXTfldval colVal;
   jsonValue->resize(Json::UInt(inList.rowCnt()));

   for (qlong row = 1; row <= inList.rowCnt(); ++row) {
      Json::Value obj = Json::Value();

      inList.getColValRef(row, 1, colVal, qfalse);
      FieldValType theType = getType(colVal);

      if (theType.valType != fftBinary && theType.valType != fftPicture && theType.valType != fftList) {
         if (theType.valType == fftCharacter) {
            obj = getStringFromEXTFldVal(colVal);
         }
         else if (theType.valType == fftInteger) {
            obj = getJsonIntFromEXTFldVal(colVal);
         }
         else if (theType.valType == fftNumber) {
            obj = getDoubleFromEXTFldVal(colVal);
         }
         else if (theType.valType == fftDate) {
            obj = getISO8601DateStringFromEXTFldVal(colVal);
         }
         else if (theType.valType == fftBoolean) {
            obj = getBoolFromEXTFldVal(colVal);
         }
      }

      (*jsonValue)[Json::UInt(row - 1)] = obj;
   }
}

/*
** Convert a list into the current value object
*/
void JsonValue::methodRowToValue(tThreadData *pThreadData)
{
   EXTqlist inList;
   if (getParamList(pThreadData, 1, inList) == qfalse) {
      error = true;
      errorMessage = "Invalid parameter 1. It must be a list.";
      return;
   }

   EXTfldval colVal, colValName;
   str255 colName;

   if (inList.rowCnt() != 1) {
      error = true;
      errorMessage = "Invalid parameter 1. The parameter must be a Row.";
      return;
   }

   Json::Value obj = Json::Value();

   for (qshort col = 1; col <= inList.colCnt(); ++col) {
      inList.getColValRef(1, col, colVal, qfalse);

      inList.getCol(col, colName);
      colValName.setChar(colName);

      // Must ignore binary and picture data since it is not support by JSON. Also ignore lists for the time being
      FieldValType fieldValType = getType(colVal);
      if (fieldValType.valType != fftBinary && fieldValType.valType != fftPicture && fieldValType.valType != fftList) {
         getValueFromEXTFldVal(pThreadData, colVal, obj, getStringFromEXTFldVal(colValName));
      }
   }

   (*jsonValue) = obj;
}

/*
** Add a column to a list based on the Json::Value type
*/
qshort JsonValue::addColForValue(EXTqlist *list, Json::Value *val, str255 &colName)
{
   qshort colNum = 0;
   qshort colPos = list->colCnt() + 1;

   switch (val->type()) {
      case Json::nullValue:
         colNum = list->addColEx(colPos, fftCharacter, dpFcharacter, 10000000, NULL, &colName, qtrue);
         break;
      case Json::intValue:
      case Json::uintValue:
         // 32 bit Integer column, unless the value only fits in 64 bits (keeps existing lists unchanged)
         colNum = list->addColEx(colPos, fftInteger, fitsInOmnisInt(*val) ? 0 : dpF64bitinteger, 0, NULL, &colName, qtrue);
         break;
      case Json::realValue:
         colNum = list->addColEx(colPos, fftNumber, dpFloat, 0, NULL, &colName, qtrue);
         break;
      case Json::stringValue:
         switch (isISO8601Date(val->asString())) { // String can also be a date, check the type
            case kISODateTime:
               //                    colNum = list->addCol(fftDate, dpFdtimeC, 0, &colName);
               //                    colNum = list->addColEx(colPos, fftDate, dpFdtimeC, 0, NULL, &colName, qtrue);
               colNum = list->addColEx(colPos, fftDate, dpFdtime2000, 0, NULL, &colName, qtrue);
               break;
            case kISODate:
               //                    colNum = list->addCol(fftDate, dpFdate2000, 0, &colName);
               colNum = list->addColEx(colPos, fftDate, dpFdate2000, 0, NULL, &colName, qtrue);
               break;
            case kISOTime:
               //                    colNum = list->addCol(fftDate, dpFtime, 0, &colName);
               colNum = list->addColEx(colPos, fftDate, dpFtime, 0, NULL, &colName, qtrue);
               break;
            default:
               colNum = list->addColEx(colPos, fftCharacter, dpFcharacter, 10000000, NULL, &colName, qtrue);
               break;
         }
         break;
      case Json::booleanValue:
         colNum = list->addColEx(colPos, fftBoolean, dpDefault, 0, NULL, &colName, qtrue);
         break;
      case Json::arrayValue:
      case Json::objectValue:
         colNum = list->addColEx(colPos, fftList, 0, 0, NULL, &colName, qtrue);
         break;
         //        case Json::objectValue:
         //            colNum = list->addColEx(colPos, fftList, dpFrow, 0, NULL, &colName, qtrue);
         //            break;
      default:
         break;
   }

   return colNum;
}

/*
** Get an EXTFldVal based on a Json::Value
*/
void JsonValue::getValueFromEXTFldVal(tThreadData *pThreadData, EXTfldval &fVal, Json::Value &val, std::string label)
{
   if (fVal.isNull()) {
      val[label] = Json::Value();
   }
   else {
      FieldValType theType = getType(fVal);

      if (theType.valType == fftCharacter) {
         val[label] = getStringFromEXTFldVal(fVal);
      }
      else if (theType.valType == fftInteger) {
         val[label] = getJsonIntFromEXTFldVal(fVal);
      }
      else if (theType.valType == fftNumber) {
         val[label] = getDoubleFromEXTFldVal(fVal);
      }
      else if (theType.valType == fftDate) {
         val[label] = getISO8601DateStringFromEXTFldVal(fVal);
      }
      else if (theType.valType == fftBoolean) {
         val[label] = getBoolFromEXTFldVal(fVal);
      }
   }
}

/*
** Get an EXTFldVal based on a Json::Value
*/
void JsonValue::getEXTFldValFromValue(tThreadData *pThreadData, EXTfldval &fVal, Json::Value *val)
{
   std::string stringCheck;

   switch (val->type()) {
      case Json::nullValue:
         fVal.setNull(fftCharacter, dpFcharacter);
         break;
      case Json::intValue:
      case Json::uintValue:
         getEXTFldValFromIntegral(fVal, *val);
         break;
      case Json::realValue:
         getEXTFldValFromDouble(fVal, val->asDouble());
         break;
      case Json::stringValue:
         // String could also be a date value in ISO8601 format
         stringCheck = val->asString();

         // Check which kind of string it is
         if (isISO8601Date(stringCheck)) {
            getEXTfldvalFromISO8601DateString(fVal, stringCheck);
         }
         else {
            getEXTFldValFromString(fVal, stringCheck);
         }
         break;
      case Json::booleanValue:
         getEXTFldValFromBool(fVal, val->asBool());
         break;
      case Json::arrayValue:
      case Json::objectValue:
         // Object and array handled above
         break;
      default:
         break;
   }
}

/*
** Make sure column col of the list holds lists and get a reference to its cell in row.
** The column type comes from the first row, so it may have been created for another type (e.g. Character for a null).
*/
static void prepareListColumn(EXTqlist *list, qlong row, qshort col, EXTfldval &colVal)
{
   ffttype colType;
   qshort colSubType;
   list->getColType(col, colType, colSubType);
   if (colType != fftList) {
      str255 name;
      list->getCol(col, qfalse, name);
      list->setCol(col, &name, fftList, 0, 0, qfalse);
   }

   list->getColValRef(row, col, colVal, qtrue);
}

/*
** Return the list held in the cell (row, col), creating it if the cell does not hold one yet
*/
EXTqlist *JsonValue::getListForColumn(EXTqlist *list, qlong row, qshort col, EXTfldval &colVal)
{
   prepareListColumn(list, row, col, colVal);

   if (getType(colVal).valType == fftList) {
      EXTqlist *cellList = colVal.getList(qfalse);
      if (cellList != nullptr)
         return cellList;
   }

   EXTqlist *newList = new EXTqlist(listVlen);
   colVal.setList(newList, qtrue);
   return newList;
}

/*
** This is a recursive method that will write an object or array and all of its children to a list.
**
** TODO:
** Ao processar um objeto (val->isObject()) verificar se estamos perante um objeto que pertence a um array.
** Neste caso esta-se a definir a row para cada linha do array. 
** Analisar se é possível definir a row apenas uma vez e, depois, usar uma cópia da estrutura.
*/
bool JsonValue::writeValueToList(tThreadData *pThreadData, EXTqlist *list, Json::Value *parent, Json::Value *val, qlong row, qshort col, const char *parentName)
{
   EXTqlist *innerList;
   EXTqlist *arrayList;
   str255 colName;
   EXTfldval colVal;
   EXTfldval colNameVal;
   std::string label;
   Json::Value innerVal;

   if (val->isNull()) {
      // Nothing to do
   }
   else if (val->isObject()) {
      // Write a single row for the object with a column name as the name value pair
      Json::Value::Members memberNames = val->getMemberNames();

      // Determine if we are adding to an existing (top-level) list or into a column
      if (col == 0)
         innerList = list;
      else
         innerList = getListForColumn(list, row, col, colVal);

      // Build set of column names in the list
      std::map<std::string, qshort> colMap;
      std::map<std::string, qshort>::iterator colMapIterator;
      qshort colCount = innerList->colCnt();
      for (qshort col = 1; col <= colCount; ++col) {
         innerList->getCol(col, qfalse, colName); // Get column name

         // Convert to string and insert in map
         colVal.setChar(colName);
         colMap[getStringFromEXTFldVal(colVal)] = col;
      }

      // Loop all member names and create a column for each (if applicable)
      Json::UInt size = val->size();
      if (size == 0) {
         innerList->addColEx(innerList->colCnt() + 1, fftCharacter, dpFcharacter, 10000000, NULL, nullptr, qtrue);
      }
      else {
         for (Json::UInt c = 1; c <= size; ++c) {
            // Check for existing column name and add if it's missing
            colMapIterator = colMap.find(memberNames[c - 1]);
            if (colMapIterator == colMap.end()) {
               // Add column for member
               colName = initStr255(memberNames[c - 1].c_str());  // jsoncpp index is off of 0
               innerVal = (*val)[memberNames[c - 1]];  // jsoncpp index is off of 0

               // Add column and add to column map
               colMap[memberNames[c - 1]] = addColForValue(innerList, &innerVal, colName);
            }
         }
      }

      // Add a row and write all the values
      qlong rowNum = innerList->insertRow();
      if (rowNum > 0) {
         Json::UInt size = val->size();
         for (Json::UInt c = 1; c <= size; ++c) { // Get Json::Value and write to column
            innerVal = (*val)[memberNames[c - 1]];  // jsoncpp index is off of 0
            writeValueToList(pThreadData, innerList, val, &innerVal, rowNum, colMap[memberNames[c - 1]], memberNames[c - 1].c_str());
         }
      }
   }
   else if (val->isArray()) {
      // Get first element without the non-const operator[], which would add a null element to an empty array
      const Json::Value &constVal = *val;
      if (constVal.size() > 0)
         innerVal = constVal[Json::UInt(0)];
      else
         innerVal = Json::Value();

      if (isObjectOrNull(innerVal)) { // Array of objects; this means a list in Omnis terms
         // Determine if we are adding to an existing (top-level) list or into a column
         if (col == 0)
            innerList = list;
         else
            innerList = getListForColumn(list, row, col, colVal);

         qlong arraySize = static_cast<qlong>(val->size());
         for (qlong r = 1; r <= arraySize; ++r) {
            innerVal = (*val)[Json::UInt(r - 1)];  // jsoncpp index is off of 0
            writeValueToList(pThreadData, innerList, val, &innerVal, r, 0);
         }
      }
      else { // Plain array
         if (col == 0) { // Stand-alone, just set the list up as the array
            arrayList = list;
         }
         else { // Part of a column
            prepareListColumn(list, row, col, colVal);
            arrayList = new EXTqlist(listVlen);
         }

         // Setup name of column to be parent element (if there is one) otherwise just name it "Element"
         if (parentName) {
            colName = initStr255(parentName);
         }
         else {
            colName = initStr255("Element");
         }

         //            innerVal = (*val)[Json::UInt(0)]; // Get first element in array
         addColForValue(arrayList, &innerVal, colName);

         qlong arraySize = static_cast<qlong>(val->size());
         for (qlong r = 0; r < arraySize; ++r) {
            qlong rowNumber = arrayList->insertRow();
            innerVal = (*val)[Json::UInt(r)]; // jsoncpp index is off of 0
            writeValueToList(pThreadData, arrayList, val, &innerVal, rowNumber, 1);
         }

         if (col != 0) {
            colVal.setList(arrayList, qtrue); // Set column in list
         }
      }

   }
   else { // Regular value
      if (row > 0 && col > 0) { // Can only write regular value if column has already been created
         // The column type comes from the first row: widen a 32 bit Integer column if this value needs 64 bits
         if (!fitsInOmnisInt(*val)) {
            ffttype colType;
            qshort colSubType;
            list->getColType(col, colType, colSubType);
            if (colType == fftInteger && colSubType != dpF64bitinteger) {
               str255 name;
               list->getCol(col, qfalse, name);
               list->setCol(col, &name, fftInteger, dpF64bitinteger, 0, qfalse);
            }
         }

         EXTfldval tempVal;
         getEXTFldValFromValue(pThreadData, tempVal, val);
         list->putColVal(row, col, tempVal);
      }
   }

   return true;
}

/*
** Get the error message
*/
void JsonValue::methodGetErrorMessage(tThreadData *pThreadData)
{
   EXTfldval valReturn;
   CHRconvFromBytes cConv(reinterpret_cast<qbyte *>(const_cast<char *>(errorMessage.c_str())), static_cast<qlong>(errorMessage.size()));
   valReturn.setChar(cConv.dataPtr(), cConv.len());
   ECOaddParam(pThreadData->mEci, &valReturn);
}

/*
** Get the error
*/
void JsonValue::methodGetError(tThreadData *pThreadData)
{
   EXTfldval fValReturn;
   getEXTFldValFromBool(fValReturn, error);
   ECOaddParam(pThreadData->mEci, &fValReturn);
}

