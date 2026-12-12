#pragma once
// MXML XML library by Michael A. Galler mikeg@nist.gov
// Purpose: Provides XML library designed to meet programatic needs for the NIST VCBT and related projects
// Start Date: 2007?
// MAG Note 2026: Need to update many parts of this! But it does work.

#ifndef DEF_MXML_HEADER
#define DEF_MXML_HEADER

#include<stdio.h>
#include<string>
#include<sstream>
#include<stdlib.h>
#include <iomanip>  // for quoted in print_token
#include <fstream>
#include <vector>
#ifndef NOT_DLL
#include<afx.h>  // MAG 250410 comment out as part of update to VS2022
#endif

typedef std::basic_stringstream<TCHAR> ustringstream;

//#ifndef MXML
//#define MXML

// This hold information about XML attributes
typedef struct Txml_props{
	std::string name;
	std::string data;
	struct Txml_props *next = nullptr;
} xml_props;


//In an element, data and subelements are mutually exclusive
typedef struct Txml_element{
	// base XML
	std::string				name;					// element name
	std::string				data;					// text content
	struct	Txml_props		*props = nullptr;		// attributes
	struct	Txml_element	*subelement = nullptr;	// subelements content

	// to help with navigation and display
	struct	Txml_element	*parent = nullptr;
	int						indents = 0;
	struct	Txml_element	*next = nullptr;
} xml_element;


// XML elements are stored in this class. Adding elements and attributes are done through this class
class mxml {
public:
	mxml();

	// Will add element if not already present, NOTE will overwrite if already present. Returns pointer to new OR found element OR NULL on error..
	xml_element *addElement(xml_element *parent,char *label);
	//xml_element* addElement(xml_element* parent, const char* label); // MAG 260326 NOTE C++ v17 or newer will need "const char" versions.

	xml_element *addElement(char *parent,char *label);

	// Will add indicated element. Returns pointer to new element or NULL on error. Allows multiple of element with same label.
	xml_element *createElement(xml_element *parent, char *label);
	xml_element *createElement(xml_element *parent, char *label, char *data);
	xml_element *createElement(xml_element *parent, char *label, int data);	// MAG added 160812
	xml_element *createElement(xml_element *parent, char *label, size_t data);	// MAG added 190908
	xml_element *createElement(xml_element *parent, char *label, double data);	// MAG added 160812
	xml_element *createElement(xml_element *parent, std::string *label);
	xml_element *createElement(xml_element *parent, std::string *label, std::string *data);
	xml_element *createElement(xml_element *parent, char *label, std::string *data);
	xml_element *createElementOrdered(xml_element *parent, char *label, char *propname, char *propval);
	xml_element *createElement(xml_element *parent, CString *label, CString *data);
	xml_element *createElement(xml_element *parent, char *label, CString *data);

	xml_element *copyElement(xml_element *parent, xml_element *oc);  // make a copy of oc, as a subelement of parent

	xml_element *getRoot(void){ return(&xmlRoot); };

	void addStylesheet(char* href, char* type);// = "text/xsl");

	// Terminology note: attributes are referred to as properties.
	// Will add property if not already present, NOTE will overwrite if already present. Returns pointer to new OR found property OR NULL on error..
	xml_props *addprop(xml_element *parent,char *name, char *data);
	//xml_props* addprop(xml_element* parent, char* name, const char* data); // MAG 260326 NOTE C++ v17 or newer will need "const char" versions.
	//xml_props* addprop(xml_element* parent, const char* name, const char* data);
	xml_props *addprop(xml_element *parent,std::string *name, std::string *data);
	xml_props* addprop(xml_element* parent, char* name, std::string* data);	// MAG added 250617
	xml_props *addprop(xml_element *parent,char *name, int data);  // MAG added 03APR07
	xml_props *addprop(xml_element *parent,char *name, float data);  // MAG added 08JUL08
	xml_props *addprop(xml_element *parent,char *name, unsigned int data);  // MAG added 08JUL08
	xml_props *addprop(xml_element *parent, CString name, int data);  // MAG added 161025
	xml_props *addprop(xml_element *parent, CString name, CString data);  // MAG added 161025
#ifdef _WIN64
	xml_props* addprop(xml_element* parent, char* name, size_t data);  // MAG added 260909 is same as unsigned int in 32bit
#endif
	int hasProp(xml_element *node,char *prop);

	// Will add indicated property. Returns pointer to new property or NULL on error. Allows multiple of property with same label.
	xml_props *createprop(xml_element *parent,char *name, char *data);
	xml_props *createprop(xml_element *parent,std::string *name, std::string *data);
	xml_props *createprop(xml_element *parent, CString name, int data);
	xml_props *createprop(xml_element *parent, char *name, int data);
	xml_props *createprop(xml_element *parent, CString name, char *data);
	xml_props *createprop(xml_element *parent, CString name, CString data);

	// Returns pointer to property with indicated name, or NULL if not found or on error.
	xml_props *getprop(xml_element *parent,char *name);
	xml_props *getprop(xml_element *parent, std::string name); // MAG 240528 add this version
	xml_props *getprop(xml_element *parent, CString name); // MAG 240528 add this version


	int getElementData(xml_element *start, char *name, std::string *dataOut); /// Returns contents of XML tag <name>contents</name>. Searches one level of subelements.

	// prints XML structure to a file
	void print_token(xml_element *pe, FILE *op);  // prints to file
	void print_token(xml_element *pe, char *op);  // prints to string
	
	xml_element *GetChildElement(xml_element *start); // MAG 240528 just return the first child element, useful when name is unknown.

	// returns pointer to named element, or nullptr (recursive), with various options on input parameters
	xml_element *element_by_name(xml_element *start, char *name);
	xml_element *element_by_name(xml_element *start, CString name);
	xml_element *element_by_name(xml_element *start, char *name, char *propreq, char *propval);
	xml_element *element_by_name(xml_element *start, char *name, char *propreq1, int propval1);
	xml_element *element_by_name(xml_element *start, char *name, char *propreq1, char *propval1, char *propreq2, char *propval2);
	xml_element *element_by_name(xml_element *start, CString name, CString propreq1, CString propval1, CString propreq2, CString propval2);
	xml_element *element_by_name(xml_element *start, char *name, char *propreq1, int propval1, char *propreq2, int propval2);
	xml_element *element_by_name(xml_element *start, std::string *name);
	xml_element *element_by_name(xml_element *start, CString name, CString propreq, CString propval);

	// Get pointer to element from an xpath
	void *element_by_xpath(xml_element *start, char *name);

	// Add an element or property from an xpath
	void *add_xpath(xml_element *start, char *name);

	// Writes data to element or property indicated in name
	void *set_xpath(xml_element *start, char *name, char *data);

	int read_xml_file(char *);			// send file name- returns 0 for failure, 1 for success
	int read_xml_file(wchar_t *);		// send file name- returns 0 for failure, 1 for success
	int read_xml_file(CString cs1);		// send file name- returns 0 for failure, 1 for success
	int read_xml_file(std::string ss1); // send file name- returns 0 for failure, 1 for success
	int read_xml_file(FILE *);			// returns 0 for failure, 1 for success

	//void set_error_string(void *);
	//int (* error_string)(char *);  // Intent to provide a method for error text to be returned to calling program. Deprecated.

	char *next_token(char *,FILE *);

	char *scan_token(xml_element *myel,char *,FILE *);

	char *GetNextString(char *source,char *dest);

	void printCSV(xml_element *start, CString label,FILE *op);

	void getLastError(char *errortext);  // pointer to return string in

	void deleteElement(xml_element *doa);
	
	int deleteProperty(xml_props *doa);

	int deletePropertyAfter(xml_props *doa);  // deletes NEXT property, linked to by doa->next

	int GetLastError(char* op);  // op must be allocated to at least 200 chars!
private:
	xml_element	xmlRoot;	// Root of the XML tree. All elements are stored in this.

	char lastError[100];  // enter error text here
	char scanline[5000];  // used for reading in tags
	char readline[2500];	// MAG 200110 needed for case where tag is over multiple lines
	std::vector<std::string>	lastErrorList;
};	// end mxml class

//#endif


#endif // DEF_MXML_HEADER