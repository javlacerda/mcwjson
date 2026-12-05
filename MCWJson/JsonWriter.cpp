#include "JsonValue.h"
#include "JsonWriter.h"

#include <dmconst.he>

#include <cfloat>
#include <charconv>
#include <cmath>
#include <cstdio>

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
** Compact JSON writer. It writes the same text as the FastWriter of the embedded jsoncpp 0.5 used before:
** - doubles with the fewest digits (15 to 17) that read back as the same value, so 9.36 is written as 9.36;
** - text in UTF-8 as it is (the jsoncpp 1.9 writers escape every non-ASCII character as \uXXXX);
** - a new line at the end.
*/

/*
** Text for a double. Integral values get ".0" so they are read back as real numbers. NaN and infinity are not valid JSON, so they
** are written as null.
*/
static std::string getJsonTextFromDouble(double value)
{
   if (!std::isfinite(value))
      return "null";

   std::string text;
   for (int precision = DBL_DIG; precision <= 17; ++precision) {
      char buffer[32];
      std::to_chars_result result = std::to_chars(buffer, buffer + sizeof(buffer), value, std::chars_format::general, precision);
      text.assign(buffer, result.ptr);

      double readBack = 0;
      std::from_chars_result check = std::from_chars(text.data(), text.data() + text.size(), readBack);
      if (check.ec == std::errc() && readBack == value)
         break;
   }

   if (text.find_first_of(".e") == std::string::npos)
      text += ".0";
   return text;
}

/*
** Append a string in quotes, escaping quotes, backslashes and control characters
*/
static void writeJsonString(std::string &output, const std::string &text)
{
   output += '"';
   for (unsigned char c : text) {
      switch (c) {
         case '"':
            output += "\\\"";
            break;
         case '\\':
            output += "\\\\";
            break;
         case '\b':
            output += "\\b";
            break;
         case '\f':
            output += "\\f";
            break;
         case '\n':
            output += "\\n";
            break;
         case '\r':
            output += "\\r";
            break;
         case '\t':
            output += "\\t";
            break;
         default:
            if (c < 0x20) {
               char buffer[8];
               snprintf(buffer, sizeof(buffer), "\\u%04X", c);
               output += buffer;
            }
            else
               output += static_cast<char>(c);
            break;
      }
   }
   output += '"';
}

/*
** Append a value and all its children
*/
static void writeJsonValue(std::string &output, const Json::Value &value)
{
   switch (value.type()) {
      case Json::nullValue:
         output += "null";
         break;
      case Json::intValue:
         output += std::to_string(value.asLargestInt());
         break;
      case Json::uintValue:
         output += std::to_string(value.asLargestUInt());
         break;
      case Json::realValue:
         output += getJsonTextFromDouble(value.asDouble());
         break;
      case Json::stringValue:
         writeJsonString(output, value.asString());
         break;
      case Json::booleanValue:
         output += value.asBool() ? "true" : "false";
         break;
      case Json::arrayValue:
         output += '[';
         for (Json::ArrayIndex index = 0; index < value.size(); ++index) {
            if (index > 0)
               output += ',';
            writeJsonValue(output, value[index]);
         }
         output += ']';
         break;
      case Json::objectValue:
         output += '{';
         for (Json::Value::const_iterator it = value.begin(); it != value.end(); ++it) {
            if (it != value.begin())
               output += ',';
            writeJsonString(output, it.name());
            output += ':';
            writeJsonValue(output, *it);
         }
         output += '}';
         break;
   }
}

/*
** Compact JSON text for a value, ending with a new line
*/
static std::string writeJson(const Json::Value &root)
{
   std::string output;
   writeJsonValue(output, root);
   output += '\n';
   return output;
}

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

   try {
      switch (funcId) {
         case cMethodWrite:
            methodWrite(pThreadData);
            break;
      }
   }
   catch (const std::exception &e) { // Exceptions must not reach Omnis: return null, as for the other errors
      errorMessage = e.what();
      EXTfldval fValReturn;
      fValReturn.setNull(fftCharacter, dpFcharacter);
      ECOaddParam(pThreadData->mEci, &fValReturn);
   }
   catch (...) {
      errorMessage = "Unexpected error.";
      EXTfldval fValReturn;
      fValReturn.setNull(fftCharacter, dpFcharacter);
      ECOaddParam(pThreadData->mEci, &fValReturn);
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
         output = writeJson(jvRoot->getJsonValue());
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
