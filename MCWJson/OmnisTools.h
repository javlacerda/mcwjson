#ifndef _OMNIS_TOOLS_H_
#define _OMNIS_TOOLS_H_

#include <string>

#include <extcomp.he>

//--------------------------------------------------------------------------------
// Thread data struct is an ease-of-use tool to keep track of the current context, 
// rather than just passing eci everywhere
//--------------------------------------------------------------------------------
struct tThreadData
{
   tThreadData(EXTCompInfo* pEci) 
   {
      mEci = pEci;
   }

   EXTCompInfo *mEci;
};

//--------------------------------------------------------------------------------
// Struct for managing EXTfldval types
//--------------------------------------------------------------------------------
struct FieldValType
{
   ffttype valType;
   qshort valSubType;
};

//--------------------------------------------------------------------------------
// get ISO 8601 std::string from Date
// Enum for types. None is intentionally zero for false
//--------------------------------------------------------------------------------
enum ISO8601DateType
{
   kISODateNone = 0,
   kISODateTime = 1,
   kISODate = 2,
   kISOTime = 3
};

//--------------------------------------------------------------------------------
// Parameter helpers
//--------------------------------------------------------------------------------
qbool getParamVar(EXTCompInfo *pEci, qshort pParamNum, EXTfldval &pOutVar);
qbool getParamList(tThreadData *pThreadData, qshort pParamNum, EXTqlist &pOutList, qbool pCanBeRow = qfalse);
FieldValType getType(EXTfldval &);
qbool isList(EXTfldval &pFVal, qbool pCanBeRow = qfalse);

std::string getStringFromEXTFldVal(EXTfldval &);
void getEXTFldValFromString(EXTfldval &, const std::string &);
bool getBoolFromEXTFldVal(EXTfldval &fVal);
void getEXTFldValFromBool(EXTfldval &fVal, bool);
int getIntFromEXTFldVal(EXTfldval &fVal);
int64_t getInt64FromEXTFldVal(EXTfldval &fVal);
void getEXTFldValFromInt(EXTfldval &fVal, int);
void getEXTFldValFromInt64(EXTfldval &fVal, int64_t);
double getDoubleFromEXTFldVal(EXTfldval &fVal);
void getEXTFldValFromDouble(EXTfldval &fVal, double);
void getEXTfldvalFromISO8601DateString(EXTfldval &, std::string);
std::string getISO8601DateStringFromEXTFldVal(EXTfldval &);

str31 initStr31(const char *);
str255 initStr255(const char *);
ISO8601DateType isISO8601Date(const std::string &);

//--------------------------------------------------------------------------------
// Generic method for retrieving an object by it's instance
//--------------------------------------------------------------------------------
template <class T>
T *getObjForInstance(tThreadData* pThreadData, qobjinst inst)
{
   if (inst == nullptr) {
      return nullptr;
   }

   inst = reinterpret_cast<qobjinst>(ECOgetNVObject(inst)); // Attempt to get super class for NV Objects that are inherited by Omnis objects
   if (inst == nullptr) {
      return nullptr;
   }

   LPARAM lparamPtr = reinterpret_cast<LPARAM>(inst);
   void *omnisPtr = ECOfindNVObject(pThreadData->mEci->mOmnisInstance, lparamPtr);
   if (omnisPtr == nullptr) {
      return nullptr;
   }

   T* retPtr = reinterpret_cast<T*>(omnisPtr); // Verify that the correct object was retrieved
   if (retPtr->objResourceId != T::objResourceId) {
      return nullptr;
   }

   return retPtr;
}

//--------------------------------------------------------------------------------
// Generic method for retrieving an object from it's EXTfldval
//--------------------------------------------------------------------------------
template <class T>
T *getObjForEXTfldval(tThreadData *pThreadData, EXTfldval &fVal)
{
   qobjinst inst;
   if (getType(fVal).valType == fftObject) {
      inst = fVal.getObjInst(qfalse);
   }
   else if (getType(fVal).valType == fftObjref) {
      inst = fVal.getObjRef();
   }
   else {
      return nullptr;
   }

   return getObjForInstance<T>(pThreadData, inst);
}

//--------------------------------------------------------------------------------
// Generic method for setting an EXTfldval with an object
//--------------------------------------------------------------------------------
template <class T>
void getEXTFldValForObj(EXTfldval& fVal, T* obj)
{
   if (obj == nullptr)
      return;

   qobjinst inst = obj->getInstance();
   fVal.setObjInst(inst, qtrue);
}

//--------------------------------------------------------------------------------
// Generic method for creating a new object in the Omnis pool
//--------------------------------------------------------------------------------
template <class T>
T *createNVObj(qshort objectType, tThreadData* pThreadData)
{
   qlong saveCompId = pThreadData->mEci->mCompId;  // Save the current comp ID

   pThreadData->mEci->mCompId = objectType; // Set the comp ID for the NEW object
   qobjinst newObjInst = EXTobjinst(pThreadData->mEci);  // Create the new object (this calls ECM_OBJCONSTRUCT)

   pThreadData->mEci->mCompId = saveCompId; // Restore the saved comp ID

   T* nvObj = getObjForInstance<T>(pThreadData, newObjInst); // Locate the newly created object pointer

   return nvObj;
}

//--------------------------------------------------------------------------------
// Generic method creating a new object in the Omnis pool from just the object
// Requires that T has the static member objResourceId set. (See NVObjBase)
//--------------------------------------------------------------------------------
template <class T>
T *createNVObj(tThreadData *pThreadData)
{
   qshort objectType = T::objResourceId;
   return createNVObj<T>(objectType, pThreadData);
}

#endif // OMNIS_TOOLS_HE_
