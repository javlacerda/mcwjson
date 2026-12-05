#include "OmnisTools.h"

#include <boost/lexical_cast.hpp>
#include <charconv>
#include <cmath>
#include <regex>

#include <dmconst.he>

/*
** Retrieves a parameter from the EXTCompInfo and places it into an EXTfldval.
** Returns false if the parameter doesn't exist or isn't compatible with EXTfldval.
*/
qbool getParamVar(EXTCompInfo* pEci, qshort pParamNum, EXTfldval &pOutVar)
{
    EXTParamInfo* param = ECOfindParamNum(pEci, pParamNum);
    if (!param)
        return qfalse;

    pOutVar.setFldVal(reinterpret_cast<qfldval>(param->mData));
    pOutVar.setReadOnly(qfalse);
    return qtrue;
}

/*
** Set an existing EXTfldval object from a std::string
*/
void getEXTFldValFromString(EXTfldval& fVal, const std::string &readString)
{
    qlong length = static_cast<qlong>(readString.size());

    char *cString = const_cast<char *>(readString.c_str()); // Cast-away constness of c_str() pointer 
    qbyte *utf8data = reinterpret_cast<qbyte *>(cString); // Feed into raw byte data
    std::unique_ptr<qchar[]> omnisString(new qchar[length]); // Allocate new qchar* string
    length = CHRunicode::utf8ToChar(utf8data, length, omnisString.get());  // Convert characters into Omnis Char Field

    fVal.setChar(omnisString.get(), length); // Set value of character field, but exclude the last character since it will be the null terminator from the C String
}

/*
** Get a std::string from an EXTfldval object
*/
std::string getStringFromEXTFldVal(EXTfldval &fVal)
{
    std::string retString;

    // Get a qchar* string
    qlong maxLength = fVal.getBinLen() + 1; // Use binary length as approximation of maximum size
    qlong length = 0, stringLength = 0;
    qchar* omnisString = new qchar[maxLength];
    fVal.getChar(maxLength, omnisString, length);

    // Translate qchar* string into UTF8 binary
    qbyte* utf8data = reinterpret_cast<qbyte*>(omnisString);
    stringLength = CHRunicode::charToUtf8(omnisString, length, utf8data);

    // Translate UTF8 binary into char* string
    char* cString = reinterpret_cast<char*> (utf8data);

    // Create standard string
    retString = std::string(cString, stringLength);

    // Clean-up
    delete[] omnisString;

    return retString;
}

/*
** Convenience method to return the type of an EXTfldval
*/
FieldValType getType(EXTfldval &fVal)
{
    FieldValType retType;
    fVal.getType(retType.valType, &retType.valSubType);
    return retType;
}

/*
** Retrieves a parameter from the EXTCompInfo and places it into an EXTqlist.
** Returns false if the parameter doesn't exist or isn't compatible with EXTqlist.
*/
qbool getParamList(tThreadData* pThreadData, qshort pParamNum, EXTqlist& pOutList, qbool pCanBeRow) {

    EXTParamInfo* param = ECOfindParamNum(pThreadData->mEci, pParamNum);
    if (!param)
        return qfalse;

    EXTfldval fval(reinterpret_cast<qfldval>(param->mData));
    if (isList(fval, pCanBeRow) != qtrue)
        return qfalse;

    fval.getList(&pOutList, qfalse);

    return qtrue;
}

/*
** Determine if an EXTfldval is a list or row (if pCanBeRow is true).
** This method does not check if the list/row is valid, just that the type is correct.
*/
qbool isList(EXTfldval& pFVal, qbool pCanBeRow)
{
    ffttype fft;
    pFVal.getType(fft);
    return ((fft == fftList || (pCanBeRow && fft == fftRow)) ? qtrue : qfalse);
}

/*
** Get a str31 object for a character constant (No string if it doesn't correspond to the conditions)
*/
str31 initStr31(const char* in)
{
    str31 theString;
    qlong length = static_cast<qlong>(strlen(in));
    if (length > 0 && length <= 31) {
        theString.setUtf8((qbyte*)in, length);
    }

    return theString;
}

/*
** Get a str255 object for a character constant (No string if it doesn't correspond to the conditions)
*/
str255 initStr255(const char* in)
{
    str255 theString;
    qlong length = static_cast<qlong>(strlen(in));
    if (length > 0 && length <= 255) {
        theString.setUtf8((qbyte*)in, length);
    }

    return theString;
}

/*
** Return a C++ bool from an EXTfldval
*/
bool getBoolFromEXTFldVal(EXTfldval &fVal)
{
    return fVal.getBool() == preBoolTrue;
}

/*
** Get an EXTfldval for a C++ bool
*/
void getEXTFldValFromBool(EXTfldval &fVal, bool valor)
{
    fVal.setBool(valor ? preBoolTrue : preBoolFalse);
}

/*
** Return a C++ int from an EXTfldval
*/
int getIntFromEXTFldVal(EXTfldval &fVal) 
{
    qlong omnInt = fVal.getLong();

    if (omnInt < INT_MIN || omnInt > INT_MAX) {
        omnInt = 0; // zero out any numbers that exceed
    }

    return static_cast<int>(omnInt);
}

/*
** Return a C++ int64 from an EXTfldval
*/
int64_t getInt64FromEXTFldVal(EXTfldval &fVal)
{
   return static_cast<int64_t>(fVal.getLong64());
}

/*
** Get an EXTfldval for a C++ int
*/
void getEXTFldValFromInt(EXTfldval &fVal, int i) 
{
    fVal.setLong(static_cast<qlong>(i));
}

/*
** Get an EXTfldval (64 bit Integer) for a C++ int64
*/
void getEXTFldValFromInt64(EXTfldval &fVal, int64_t i)
{
   fVal.setLong64(static_cast<qlong64>(i));
}

/*
** Return a C++ double from an EXTfldval.
** For Numbers with a fixed number of decimal places (0dp to 14dp), the value Omnis returns can be one binary step away
** from the decimal value it shows (e.g. 9.360000000000001 for 9.36 in a 4dp field). The value is rounded to its decimal
** places, which gives the double closest to the decimal number. Floating numbers are returned as they are.
*/
double getDoubleFromEXTFldVal(EXTfldval& fVal)
{
   qreal omnReal;
   qshort dp;
   fVal.getNum(omnReal, dp);

   double value = static_cast<double>(omnReal);

   qshort decimals = dp & dpFmask;
   if (decimals < dpFloat && std::isfinite(value)) {
      char buffer[64];
      std::to_chars_result text = std::to_chars(buffer, buffer + sizeof(buffer), value, std::chars_format::fixed, decimals);
      if (text.ec == std::errc()) { // Very large values do not fit in the buffer, but they have no decimal part to round
         double rounded;
         if (std::from_chars(buffer, text.ptr, rounded).ec == std::errc())
            value = rounded;
      }
   }

   return value;
}

/*
** Get an EXTfldval for a C++ double
*/
void getEXTFldValFromDouble(EXTfldval& fVal, double d) 
{
    qreal omnReal = static_cast<qreal>(d);
    qshort dp = dpFmask;
    fVal.setNum(omnReal, dp);
}

/*
** Get an EXTfldval for a C time
*/
void getEXTFldValFromTime(EXTfldval& fVal, struct tm* cTime) 
{
    datestamptype convDate;

    // Date
    convDate.mYear = static_cast<qshort>(cTime->tm_year + 1900);  // Years since 1900
    convDate.mMonth = static_cast<char>(cTime->tm_mon + 1); // 0 = January, 11 = December
    convDate.mDay = static_cast<char>(cTime->tm_mday);
    convDate.mDateOk = static_cast<char>(qtrue);

    // Time
    convDate.mHour = static_cast<char>(cTime->tm_hour);
    convDate.mMin = static_cast<char>(cTime->tm_min);
    convDate.mSec = static_cast<char>(cTime->tm_sec);
    convDate.mTimeOk = static_cast<char>(qtrue);

    convDate.mHunOk = static_cast<char>(qfalse);

    fVal.setDate(convDate, dpFdtimeC);
}

/*
** Get an ISO 8601 Formatted Date String from EXTFldVal
*/
std::string getISO8601DateStringFromEXTFldVal(EXTfldval& fVal) 
{
    datestamptype theDate;
    std::string retString;
    std::stringstream sin;

    fVal.getDate(theDate, dpFdtimeC);
    FieldValType theType = getType(fVal);

    if (theType.valType != fftDate)
        return "";

    // Set date part of string
    if (theDate.mDateOk == qtrue && !(theType.valSubType == dpFdtimeC || theType.valSubType == dpFtime)) {
        sin << int(theDate.mYear);
        if (theDate.mMonth < 10) {
            sin << "-0" << int(theDate.mMonth);
        }
        else {
            sin << "-" << int(theDate.mMonth);
        }
        if (theDate.mDay < 10) {
            sin << "-0" << int(theDate.mDay);
        }
        else {
            sin << "-" << int(theDate.mDay);
        }
    }

    // Set time part of string
    if (theDate.mTimeOk == qtrue
        && !(theType.valSubType == dpFdate1900
            || theType.valSubType == dpFdate1980
            || theType.valSubType == dpFdate2000)) {
        sin << "T";
        if (theDate.mHour < 10) {
            sin << "0" << int(theDate.mHour);
        }
        else {
            sin << int(theDate.mHour);
        }
        if (theDate.mMin < 10) {
            sin << ":0" << int(theDate.mMin);
        }
        else {
            sin << ":" << int(theDate.mMin);
        }
        if (theDate.mSecOk) {
            if (theDate.mSec < 10) {
                sin << ":0" << int(theDate.mSec);
            }
            else {
                sin << ":" << int(theDate.mSec);
            }
        }
        // NOTE: Even though Omnis contains hundredths data, it is not part of the ISO8601 format
    }

    // Place string into return value
    retString = sin.str();
    return retString;
}

/*
** RegExs used for date-checking
*/
static std::regex dateCheck = std::regex("^(\\d{4})-(\\d{1,2})-(\\d{1,2})$");  // Regex: ^\d+-\d{1,2}-\d{1,2}$ -- Looks like 2011-09-02 or 2011-9-2
static std::regex timeCheck = std::regex("^T(\\d{1,2}):(\\d{1,2}):?(\\d{0,2})\\.?(\\d*)Z?$");  // Regex: ^T\d{1,2}:\d{1,2}:\d{1,2}\.?\d*Z?$ -- Looks like T20:09:02.34398Z 
static std::regex datetimeCheck = std::regex("^(\\d{4})-(\\d{1,2})-(\\d{1,2})T(\\d{1,2}):(\\d{1,2}):?(\\d{0,2})\\.?(\\d*)Z?$");  // Combination of date and time check.

/*
** This method determines if a string is an ISO8601 Date
*/
ISO8601DateType isISO8601Date(const std::string &dateString)
{
    if (std::regex_match(dateString, datetimeCheck)) {
        return kISODateTime;
    }
    else if (std::regex_match(dateString, dateCheck)) {
        return kISODate;
    }
    else if (std::regex_match(dateString, timeCheck)) {
        return kISOTime;
    }

    return kISODateNone;
}

/*
** This method sets up the passed in EXTfldval with a date representing the ISO8601 Date passed in
*/
void getEXTfldvalFromISO8601DateString(EXTfldval& fVal, std::string dateString)
{
    std::smatch theMatch;
    datestamptype theDate;

    if (std::regex_match(dateString, theMatch, datetimeCheck)) {
        // Match date/time
        fVal.setEmpty(fftDate, dpFdtimeC);
        fVal.getDate(theDate);

        theDate.mDateOk = qtrue;
        theDate.mYear = boost::lexical_cast<qshort>(theMatch[1]);  // First match is year
        theDate.mMonth = (char)boost::lexical_cast<qshort>(theMatch[2]);  // Second match is month
        theDate.mDay = (char)boost::lexical_cast<qshort>(theMatch[3]);  // Third match is day

        theDate.mTimeOk = qtrue;
        theDate.mHour = (char)boost::lexical_cast<qshort>(theMatch[4]);  // Fourth match is hour
        theDate.mMin = (char)boost::lexical_cast<qshort>(theMatch[5]);  // Fifth match is minute

        theDate.mSecOk = qfalse;
        theDate.mHunOk = qfalse;

        // Optional matches
        if (theMatch[6].matched && theMatch[6].length() > 0) {
            // Appears to have the seconds portion
            theDate.mSecOk = qtrue;
            theDate.mSec = boost::lexical_cast<int>(theMatch[6]);  // Sixth match is seconds
        }

        fVal.setDate(theDate, dpFdtimeC);
    }
    else if (std::regex_match(dateString, theMatch, dateCheck)) {
        // Match date
        fVal.setEmpty(fftDate, dpFdate2000);
        fVal.getDate(theDate);

        theDate.mDateOk = qtrue;
        theDate.mYear = boost::lexical_cast<qshort>(theMatch[1]);  // First match is year
        theDate.mMonth = (char)boost::lexical_cast<qshort>(theMatch[2]);  // Second match is month
        theDate.mDay = (char)boost::lexical_cast<qshort>(theMatch[3]);  // Third match is day

        theDate.mTimeOk = qfalse;
        theDate.mSecOk = qfalse;
        theDate.mHunOk = qfalse;

        fVal.setDate(theDate, dpFdate2000);
    }
    else if (std::regex_match(dateString, theMatch, timeCheck)) {
        // Match time
        fVal.setEmpty(fftDate, dpFtime);
        fVal.getDate(theDate);

        theDate.mDateOk = qfalse;
        theDate.mTimeOk = qtrue;
        theDate.mHour = (char)boost::lexical_cast<qshort>(theMatch[1]);  // First match is hour
        theDate.mMin = (char)boost::lexical_cast<qshort>(theMatch[2]);  // Second match is minute

        theDate.mSecOk = qfalse;
        theDate.mHunOk = qfalse;

        // Optional matches
        if (theMatch[3].matched && theMatch[3].length() > 0) {
            // Appears to have the seconds portion
            theDate.mSecOk = qtrue;
            theDate.mSec = (char)boost::lexical_cast<qshort>(theMatch[3]);  // Third match is seconds
        }

        fVal.setDate(theDate);
    }
}

