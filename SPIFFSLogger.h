/*
SPIFFSLogger - A minimal library for binary data logging in ESP8266
Copyright (C) 2018 Mario Falcao

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as published
by the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU Lesser General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef __SPIFFSLOGGER_H__
#define __SPIFFSLOGGER_H__

#include "SPIFFSLoggerBase.h"

/**
 * Represents a data element as stored in SPIFFS, along with the creation timestamp.
 * 
 * @tparam T  type to store, e.g. a struct.
 */
template <class T>
struct SPIFFSLogData
{
    time_t timestampUTC; /**< creation time in UTC */
    T data;              /**< data of type T */
};

/**
 * Minimal class template for binary data logging in ESP8266 SPIFFS.
 * 
 * Makes it easy to read, write and keep logs of relevant data, such as sensor readings in an efficient way,
 * by storing data in raw, binary format along with a time_t. One file is created per UTC day to store the 
 * respective data, and deleted once it has reached the defined maximum age.
 * 
 * @tparam T  type to store, e.g. a struct.
 */
template <class T>
class SPIFFSLogger : public SPIFFSLoggerBase
{
  SPIFFSLogData<T> latestRecord_;
  SPIFFSLogData<T> firstRecord_;
  public:
    /**
     * Default constructor for SPIFFSLogger.
     * 
     * @param directory        char array with the base directory where files will be stored. Should not include
     *                         trailing slash and should be 20 characters or less.
     * @param daysToKeep       number of days to keep in flash. Once files are past this age, they are deleted.
     * @param processInterval  milliseconds between file directory updates and file rotation.
     */
    SPIFFSLogger(const char *directory, uint16_t daysToKeep = 7, uint16_t processInterval = 1000);

    /**
     * Write the specified value to the end of the current log file, with the current timestamp.
     * 
     * @param value  the value to write
     */
    size_t write(const T &value);
    size_t write(time_t time,const T &value);

    /**
     * Read data from a daily logfile into a buffer.
     * 
     * @param output    buffer where data will be written
     * @param date      time_t representing the date of the file
     * @param startIdx  0-based index of the entries to read (row number)
     * @param maxCount  maximum number of entries to read
     * @return          number of entries read
     */

    size_t readRows(SPIFFSLogData<T> *output, time_t date, size_t startIdx, size_t maxCount);
    size_t readRowsF(SPIFFSLogData<T> *output, File *f, size_t startIdx, size_t maxCount);
    bool readRowsFOpen(time_t date,File *f);
    size_t readRowsBetween(SPIFFSLogData<T> *output, time_t fromTime, time_t toTime, size_t startIdx, size_t maxCount);

    /**
     * Get the number of entries for the specified date.
     * 
     * @param date  a time_t representing the day to check
     * @return      number of entries
     */
    size_t rowCount(time_t date);

    /**
     * Get the number of entries in the specified file.
     * 
     * @param logFile  a File object for a valid logfile
     * @return         number of entries
     */
    size_t rowCount(File &logFile);
    size_t readLatestRecord(SPIFFSLogData<T> *output);
    size_t readFirstRecord(SPIFFSLogData<T> *output);
    size_t latestRecord(SPIFFSLogData<T> *output);
    size_t firstRecord(SPIFFSLogData<T> *output);
    time_t firstRecordTimestampUTC();
};


template <class T>
size_t SPIFFSLogger<T>::latestRecord(SPIFFSLogData<T> *output)
{
    size_t readed;
    *output=latestRecord_;
    if (latestRecord_.timestampUTC) return 1;
    readed=readLatestRecord(output);
    if (readed) latestRecord_=*output;
    return readed;
}
template <class T>
size_t SPIFFSLogger<T>::firstRecord(SPIFFSLogData<T> *output)
{
    size_t readed;
    *output=firstRecord_;
    if (firstRecord_.timestampUTC) return 1;
    readed=readFirstRecord(output);
    if (readed) firstRecord_=*output;
    return readed;
}
template <class T>
time_t SPIFFSLogger<T>::firstRecordTimestampUTC()
{
    size_t valid;
    SPIFFSLogData<T> record;
    valid=firstRecord(&record);
    if (valid) return record.timestampUTC;
    return 0;
}

template <class T>
SPIFFSLogger<T>::SPIFFSLogger(const char *directory, uint16_t daysToKeep, uint16_t processInterval)
    : SPIFFSLoggerBase(directory, daysToKeep, processInterval)
{
    latestRecord_.timestampUTC=0;
}

template <class T>
size_t SPIFFSLogger<T>::write(const T &value)
{
    return write( time(nullptr),value);
}
template <class T>
size_t SPIFFSLogger<T>::write(time_t time,const T &value)
{
    struct SPIFFSLogData<T> data;
    size_t written;
    data.timestampUTC = time;
    data.data = value;
    File f = SPIFFS.open(this->_curPath, "a");
    if (!f)  {
        Serial.println("File couldn't be opened!");
        return 0;
    }
    written=f.write((uint8_t *)&data, sizeof(data));
    f.close();
    if (written) latestRecord_=data;
    return written;
}

template <class T>
size_t SPIFFSLogger<T>::readRowsF(SPIFFSLogData<T> *output, File *f, size_t startIdx, size_t maxCount)
{
    if (!f->seek(startIdx * sizeof(SPIFFSLogData<T>))) return 0;
    size_t readed= f->read((uint8_t *)output, maxCount * sizeof(SPIFFSLogData<T>));
    return readed/sizeof(SPIFFSLogData<T>);
}

template <class T>
bool SPIFFSLogger<T>::readRowsFOpen(time_t date,File *f)
{
    char path[32];
    this->_pathFromDate(path, date);
    if (!SPIFFS.exists(path))
        return false;
    *f = SPIFFS.open(path, "r");
    return (*f)? true:false;
}
template <class T>
size_t SPIFFSLogger<T>::readRows(SPIFFSLogData<T> *output, time_t date, size_t startIdx, size_t maxCount)
{
    File f;
    if (!readRowsFOpen(date,&f)) return 0;
    maxCount=readRowsF(output,&f,startIdx,maxCount);
    f.close();

    return maxCount;
}

template <class T>
size_t SPIFFSLogger<T>::readFirstRecord(SPIFFSLogData<T> *output)
{
    File f;
    size_t maxCount;
    size_t size=0;
    String path=getFirstFile();
    f = SPIFFS.open(path, "r");
    if (f) {
        maxCount=rowCount(f);
        if (maxCount) {
            size=readRowsF(output,&f,0,1);
        }
        f.close();
    }
    return size;
}
template <class T>
size_t SPIFFSLogger<T>::readLatestRecord(SPIFFSLogData<T> *output)
{
    File f;
    size_t maxCount;
    size_t size=0;
    String path=getLatestFile();
    f = SPIFFS.open(path, "r");
    if (f) {
        maxCount=rowCount(f);
        if (maxCount) {
            size=readRowsF(output,&f,maxCount-1,1);
        }
        f.close();
    }
    return size;
}
template <class T>
size_t SPIFFSLogger<T>::readRowsBetween(SPIFFSLogData<T> *output, time_t fromTime, time_t toTime, size_t startIdx, size_t maxCount)
{
    const time_t startDay = fromTime / 86400 * 86400;
    const uint8_t dirLen = strlen(this->_directory);
    Dir logDir = SPIFFS.openDir(this->_directory);

    size_t hits = 0;
    size_t copied = 0;
    while (logDir.next() && copied < maxCount)
    {
        const char *dateStart = logDir.fileName().c_str() + dirLen + 1;
        const time_t midnight = SPIFFSLoggerBase::_filenameToDate(dateStart);
        if (midnight < startDay || midnight > toTime)
            continue;

        size_t idx = 0;
        File f = logDir.openFile("r");
        const size_t rowCount = this->rowCount(f);
        time_t currentTime;

        while (idx < rowCount && copied < maxCount)
        {
            f.seek(idx * sizeof(SPIFFSLogData<T>));
            f.read((uint8_t *)&currentTime, sizeof(time_t)); // read only the timestamp

            if (currentTime > toTime)
                break; // we got all we needed from this file
            if (currentTime >= fromTime)
            { // match
                hits++;
                if (hits > startIdx)
                {
                   // SPIFFSLogData<T> *curOutput = output + (copied * sizeof(SPIFFSLogData<T>));
                    SPIFFSLogData<T> *curOutput = output + copied;
                    // copy the timestamp
                    memcpy(curOutput, &currentTime, sizeof(time_t));

                    // read the remaining data directly
                    f.read((uint8_t *)curOutput + sizeof(time_t), sizeof(SPIFFSLogData<T>) - sizeof(time_t));

                    copied++;
                }
            }

            idx++;
        }

        f.close();
    }

    return copied;
}

template <class T>
size_t SPIFFSLogger<T>::rowCount(time_t date)
{
    char path[32];
    this->_pathFromDate(path, date);

    if (!SPIFFS.exists(path))
        return 0;

    File f = SPIFFS.open(path, "r");
    const size_t rows = this->rowCount(f);
    f.close();

    return rows;
}



template <class T>
size_t SPIFFSLogger<T>::rowCount(File &f)
{
    return f.size() / sizeof(SPIFFSLogData<T>);
}

#endif // __SPIFFSLOGGER_H__
