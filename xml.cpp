#include <string.h>
#include "xml.h"
namespace xml {
    String xmlTag(const char* tag,bool ending,String args) {
        String ret;
        ret.reserve(strlen(tag)+2+((ending)?1:0)+((args.length()>0)? args.length()+1:0));
        ret="<";
        ret+=(ending)? "/":emptyString;
        ret+=String(tag);
        ret+=(args.length()>0)? " "+String(args):emptyString; 
        ret+=">";    
        return ret;
    }
    
    String xmlTag(const char* tag,const String &innerHtml) {
        return xmlTag(tag)+innerHtml+xmlTag(tag,true);
    }
    String xmlTag(const char* tag,const char *innerHtml) {
        return xmlTag(tag,String(innerHtml));
    }
    String xmlTag(const String &tag,const String &innerHtml) {
        return xmlTag(tag.c_str(),innerHtml);
    }
}