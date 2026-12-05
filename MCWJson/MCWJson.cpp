/*
** MCWQRJson - Omnis External Component for JSON handling using the RapidJSON library.
** DLL Entry point
*/

#include "MCWJson.h"
#include "JsonValue.h"
#include "JsonReader.h"
#include "JsonWriter.h"

const qshort VERSION_MAJOR = 1;
const qshort VERSION_MINOR = 96;

/*
** Objects
*/
ECOobject objectsTable[] =
{
   cJsonValue,  cJsonValue,  0, cJsonObjGroup,
   cJsonReader, cJsonReader, 0, cJsonObjGroup,
   cJsonWriter, cJsonWriter, 0, cJsonObjGroup
};

const qshort cObjCount = sizeof(objectsTable) / sizeof(ECOobject);

const qshort JsonValue::objResourceId = cJsonValue;
const qshort JsonReader::objResourceId = cJsonReader;
const qshort JsonWriter::objResourceId = cJsonWriter;

/*
** Entry point for the DLL. This is the function always called by Omnis.
*/
extern "C" LRESULT OMNISWNDPROC MCWJsonWndProc(HWND hwnd, UINT Msg, WPARAM wParam, LPARAM lParam, EXTCompInfo *eci)
{
   ECOsetupCallbacks(hwnd, eci);

   switch (Msg) {
   case ECM_CONNECT:
      return EXT_FLAG_LOADED | EXT_FLAG_NVOBJECTS | EXT_FLAG_REMAINLOADED | EXT_FLAG_ALWAYS_USABLE;

   case ECM_DISCONNECT:
      break;

   case ECM_GETOBJECT:
      return ECOreturnObjects(gInstLib, eci, &objectsTable[0], cObjCount);

   case ECM_OBJCONSTRUCT: {
      void *nvObj = ECOfindNVObject(eci->mOmnisInstance, lParam);
      if (nvObj != nullptr) {
         return qtrue;
      }

      tThreadData threadData(eci);

      switch (eci->mCompId) {
      case cJsonValue:
         ECOinsertNVObject(eci->mOmnisInstance, lParam, JsonValue::create(reinterpret_cast<qobjinst>(lParam), &threadData));
         return qtrue;
      case cJsonReader:
         ECOinsertNVObject(eci->mOmnisInstance, lParam, JsonReader::create(reinterpret_cast<qobjinst>(lParam), &threadData));
         return qtrue;
      case cJsonWriter:
         ECOinsertNVObject(eci->mOmnisInstance, lParam, JsonWriter::create(reinterpret_cast<qobjinst>(lParam), &threadData));
         return qtrue;
      }
      return qfalse;
   }

   case ECM_OBJDESTRUCT: {
      if (ECM_WPARAM_OBJINFO == wParam) {
         void *obj = ECOremoveNVObject(eci->mOmnisInstance, lParam);
         if (obj != nullptr) {
            switch (eci->mCompId) {
            case cJsonValue: {
               JsonValue *json = reinterpret_cast<JsonValue *>(obj);
               delete json;
               json = nullptr;
               break;
            }
            case cJsonReader: {
               JsonReader *json = reinterpret_cast<JsonReader *>(obj);
               delete json;
               json = nullptr;
               break;
            }
            case cJsonWriter: {
               JsonWriter *json = reinterpret_cast<JsonWriter *>(obj);
               delete json;
               json = nullptr;
               break;
            }
            default:
               break;
            }
         }
      }
      return qtrue;
   }

   case ECM_GETMETHODNAME:
      switch (eci->mCompId) {
      case cJsonValue:
         return JsonValue::returnMethods(eci);
      case cJsonReader:
         return JsonReader::returnMethods(eci);
      case cJsonWriter:
         return JsonWriter::returnMethods(eci);
      }
      return qtrue;

   case ECM_GETPROPNAME: {
      if (eci->mCompId == cJsonValue) {
         return JsonValue::returnProperties(eci);
      }
      return qfalse;
   }

   case ECM_PROPERTYCANASSIGN: {
      if (eci->mCompId == cJsonValue) {
         return JsonValue::canAssignProperty(ECOgetId(eci));
      }
      return qfalse;
   }

   case ECM_METHODCALL: {
      void *obj = ECOfindNVObject(eci->mOmnisInstance, lParam);
      if (obj != nullptr) {
         tThreadData threadData(eci);

         switch (eci->mCompId) {
         case cJsonValue: {
            JsonValue *json = reinterpret_cast<JsonValue *>(obj);
            return json->methodCall(&threadData);
         }
         case cJsonReader: {
            JsonReader *json = reinterpret_cast<JsonReader *>(obj);
            return json->methodCall(&threadData);
         }
         case cJsonWriter: {
            JsonWriter *json = reinterpret_cast<JsonWriter *>(obj);
            return json->methodCall(&threadData);
         }
         }
      }
      return qfalse;
   }

   case ECM_OBJECT_COPY: {
      objCopyInfo *copyInfo = reinterpret_cast<objCopyInfo *>(lParam);
      void *srcObj = ECOfindNVObject(eci->mOmnisInstance, copyInfo->mSourceObject);

      if (srcObj != nullptr) {
         tThreadData threadData(eci);
         void *destObj = ECOfindNVObject(eci->mOmnisInstance, copyInfo->mDestinationObject);

         switch (eci->mCompId) {
         case cJsonValue:
            JsonValue::copy(
               copyInfo,
               reinterpret_cast<JsonValue *>(srcObj),
               reinterpret_cast<JsonValue *>(destObj),
               &threadData);
            break;
         case cJsonReader:
            JsonReader::copy(
               copyInfo,
               reinterpret_cast<JsonReader *>(srcObj),
               reinterpret_cast<JsonReader *>(destObj),
               &threadData);
            break;
         case cJsonWriter:
            JsonWriter::copy(
               copyInfo,
               reinterpret_cast<JsonWriter *>(srcObj),
               reinterpret_cast<JsonWriter *>(destObj),
               &threadData);
            break;
         }
      }
      return qtrue;
   }

   case ECM_GETPROPERTY: {
      void *obj = ECOfindNVObject(eci->mOmnisInstance, lParam);
      if (obj != nullptr) {
         if (eci->mCompId == cJsonValue) {
            JsonValue *json = reinterpret_cast<JsonValue *>(obj);
            tThreadData threadData(eci);
            return json->getProperty(&threadData);
         }
      }
      return qfalse;
   }

   case ECM_SETPROPERTY: {
      void *obj = ECOfindNVObject(eci->mOmnisInstance, lParam);
      if (obj != nullptr) {
         if (eci->mCompId == cJsonValue) {
            tThreadData threadData(eci);
            JsonValue *json = reinterpret_cast<JsonValue *>(obj);
            return json->setProperty(&threadData);
         }
      }
      return qfalse;
   }

   case ECM_CONSTPREFIX: {
      EXTfldval exfldval;
      str80 conPrefix;

      RESloadString(gInstLib, kConstResourcePrefix, conPrefix);
      exfldval.setChar(conPrefix);

      ECOaddParam(eci, &exfldval);
      return qtrue;
   }

   case ECM_GETCONSTNAME:
      return ECOreturnConstants(gInstLib, eci, kConstResourceStart, kConstResourceEnd);

   case ECM_GETCOMPLIBINFO:
      return ECOreturnCompInfo(gInstLib, eci, LIB_RES_NAME, 0);

   case ECM_GETVERSION:
      return ECOreturnVersion(VERSION_MAJOR, VERSION_MINOR);

   case ECM_ISUNICODE:
      return qtrue;
   }

   return WNDdefWindowProc(hwnd, Msg, wParam, lParam, eci);
}
