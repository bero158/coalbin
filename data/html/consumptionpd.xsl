<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
<xsl:output method="html" />
    <xsl:template match="/">
        <html xmlns="http://www.w3.org/1999/xhtml">
        
        <head>
        <meta charset="utf-8"/>
        <script type="text/javascript" src="unixtime.js"></script> 
        <link rel="stylesheet" type="text/css" href="coal.css" />
        <title>Fill-ups</title>
        </head>
        <body>
        <div id="wrap">
            <table>
                <th>#</th><th>Date</th><th>s</th><th>kg</th><th>Avg. Out Temp.</th>
             <xsl:for-each select="feedpd/row">
                <tr>
                <td class="col-rownr">
                    <xsl:value-of select="@id" />
                </td>
                <td>
                    <label>
                        <xsl:attribute name="id">
                            <xsl:value-of select="@id" />
                        </xsl:attribute>
                    </label>
                     <script>
                        document.getElementById("<xsl:value-of select="@id" />").innerHTML = dateToHuman(<xsl:value-of select="tStamp" />);
                    </script> 
                </td>
                <td class="col-value">
                    <xsl:value-of select="interval" />
                </td>
                <td class="col-value">
                    <xsl:value-of select="weight" />
                </td>
                <td class="col-value">
                    <xsl:value-of select="outt" />
                </td>
                </tr>
                </xsl:for-each>
            </table>
        <a href="/consumptionpd.csv">Save as CSV</a>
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