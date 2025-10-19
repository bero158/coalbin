<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">

    <xsl:output method="html" />
    <xsl:template match="/">
        <html xmlns="http://www.w3.org/1999/xhtml">
        <head>
        <meta charset="utf-8"/>
        <script type="text/javascript" src="unixtime.js"></script> 
        <script type="text/javascript" src="gauge.js"></script> 
        <link rel="stylesheet" type="text/css" href="coal.css" />
        
        <noscript><meta http-equiv="refresh" content="10" /></noscript> 
        <script>
            setTimeout('document.location=document.location',10000) 
        </script>
        <title>Actual Data</title>
        <script>
            function onload_setup() {

            <xsl:for-each select="root/row"> 
                <xsl:if  test="code=&quot;bfulp&quot;">
                            range_change_event(<xsl:value-of select="value" />);
                </xsl:if>
                 <xsl:if  test="code=&quot;cslfu&quot;">
                            cslfu.innerHTML=secondsToHrt(<xsl:value-of select="value" />);
                </xsl:if>
            </xsl:for-each> 
            }

        </script>
        </head>
        <body onload="onload_setup()">
        <div id="left-picture">
        <div id="gauge">
            <img id="meter_needle" src="needle.svg" alt="" />
            <img id="meter" src="metter.svg" alt="" />
        </div>
        <div id="lpvalues">
         <xsl:for-each select="root/row[code=&quot;bfulp&quot; or code=&quot;cslfu&quot; or code=&quot;feedg&quot; or code=&quot;cslfw&quot;]">
             <div class="lpvalue">
             <xsl:attribute name="id">
                <xsl:value-of select="code" />
             </xsl:attribute>
             <xsl:value-of select="value" /> <xsl:text> </xsl:text>
            <xsl:value-of select="unit" /> 
            </div>
        </xsl:for-each> 
        </div>
        </div>
        <div id="actualdata">
             <xsl:for-each select="root/row[not (code=&quot;bfulp&quot; or code=&quot;cslfu&quot; or code=&quot;feedg&quot; or code=&quot;cslfw&quot;)]">
             <div id="row">
             <div id="title">
                  <xsl:value-of select="text" />
                </div>
                <xsl:call-template name="objects" />
                </div>
            </xsl:for-each>
        </div>
        </body>
        </html>
    </xsl:template>

    
    
    <xsl:template name="objects">
            <div id="value">
            <xsl:choose>
            <xsl:when test="object=&quot;text&quot;">
                    <class>
                    <xsl:attribute name="id">
                        <xsl:value-of select="code" />
                    </xsl:attribute>
                    <xsl:value-of select="value" />
                </class>
                 
            </xsl:when>
            <xsl:when test="object=&quot;stime&quot;">
                <class>
                    <xsl:attribute name="id">
                        <xsl:value-of select="code" />
                    </xsl:attribute>
                </class>
                 <script>
                    document.getElementById("<xsl:value-of select="code" />").innerHTML = timeToHuman(<xsl:value-of select="value" />);
                </script> 
            </xsl:when>
            <xsl:when test="object=&quot;input&quot;">
                    <input>
                        <xsl:attribute name="value">
                            <xsl:value-of select="value" />
                        </xsl:attribute>
                        <xsl:if test="code=&quot;passw&quot;">
                        <xsl:attribute name="type">password</xsl:attribute>
                        </xsl:if>
                        <xsl:attribute name="id">
                            <xsl:value-of select="code" />
                        </xsl:attribute>
                        <xsl:attribute name="name">
                            <xsl:value-of select="code" />
                        </xsl:attribute>
                    </input>
            </xsl:when>
            
           
        </xsl:choose>
                </div>
<div id="unit">
        <xsl:value-of select="unit" />
        </div>
 
            
    </xsl:template>

</xsl:stylesheet> 