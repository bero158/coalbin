#include <WString.h>
namespace xml {
    String xmlTag(const char* tag,bool ending=false,String args=emptyString);
    String xmlTag(const char* tag,const String &innerHtml);
    String xmlTag(const char* tag,const char *innerHtml);
    String xmlTag(const String &tag,const String &innerHtml);
}