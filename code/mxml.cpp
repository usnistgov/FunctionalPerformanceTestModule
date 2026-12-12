// MAG Create file
// Purpose in header file

#include "mxml.h"

//#ifdef VCBT_CENTER
//#define strcpy_s strcpy
//#define strcat_s strcat
//#define sprintf_s sprintf
//#define strncpy_s strncpy
//#endif

//#ifdef CONFIG_GEN
//#define strcpy_s strcpy
//#define strcat_s strcat
//#define sprintf_s sprintf
//#define strncpy_s strncpy
//#endif


// Init for mxml class
mxml::mxml()
{
	xmlRoot.next = nullptr;
	xmlRoot.props = nullptr;
	xmlRoot.parent = nullptr;
	xmlRoot.subelement = nullptr;
	xmlRoot.name = "DocRoot";
	xmlRoot.data = "";
	xmlRoot.indents = -1;

	scanline[0] = 0;
	lastError[0] = 0;
	readline[0] = 0;
	//error_string = nullptr; // this should be set later
}


// if token already exists, pointer to existing token is returned
xml_element 
*mxml::addElement(xml_element *parent,char *label)
{
	xml_element* temp = nullptr;

	if(parent == nullptr){
		//error_string("Error- add nullptr parent token");
		return(nullptr);
	}
	if(strlen(label) == 0){
		//error_string("Error- add token with no label");
		return(nullptr);
	}
	temp = element_by_name(parent,label);
	if(temp != nullptr) return(temp);
	
	return(createElement(parent,label));
}

/*
// MAG 260326 add "const char" version to support C++ v20, enable as necessary
xml_element
* mxml::addElement(xml_element* parent, const char* label)
{
	xml_element* temp = nullptr;
	std::string newlabel;

	if (label == NULL) return nullptr;
	newlabel = label;

	return addElement(parent, newlabel.data());
}
*/

// if token already exists, pointer to existing token is returned
xml_element 
*mxml::addElement(char *parent,char *label)
{
	xml_element *temp = nullptr;

	if(parent == nullptr){
		//error_string("Error in file- add nullptr parent token");
		return(nullptr);
	}
	if(strlen(label) == 0){
		//error_string("Error in file- add token with no label");
		return(nullptr);
	}
	temp = element_by_name(&xmlRoot,parent);
	if(temp == nullptr) return(nullptr);
	
	return(addElement(temp,label));
}


// MAG added 160812
// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, char *label, int data)
{
	char ch1[20] = {};

	// check inputs for validity
	if ((parent == nullptr) || (label == nullptr)) return nullptr;

	sprintf_s(ch1, 20,"%d",data);

	return(createElement(parent, label, ch1));
}


// MAG added 190918
// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, char *label, size_t data) 
{
	char ch1[20] = {};

	// check inputs for validity
	if ((parent == nullptr) || (label == nullptr)) return nullptr;

	sprintf_s(ch1, 20, "%zu", data);

	return(createElement(parent, label, ch1));
}


// MAG added 160812
// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element* parent, char* label, double data)
{
	char ch1[20] = {};

	// check inputs for validity
	if ((parent == nullptr) || (label == nullptr)) return nullptr;

	sprintf_s(ch1, 20, "%f", data);

	return(createElement(parent, label, ch1));
}


// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, char *label, char *data)
{
	xml_element *temp = nullptr;
	
	// check inputs for validity
	if ((parent == nullptr) || (label == nullptr) || (data == nullptr)) return nullptr;
	
	temp = createElement(parent, label);
	if (temp == nullptr) return nullptr;
	temp->data = data;

	return temp;
}


#ifdef CSTRINGSTUFF // MAG 150926 hack so this works in VC6
// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, std::string *label, std::string *data)
{
	xml_element *temp = nullptr;

	// check inputs for validity
	if ((parent == nullptr) || (label == nullptr) || (data == nullptr)) return nullptr;

	if (data == nullptr) return nullptr;

	temp = createElement(parent, label);
	if (temp == nullptr) return nullptr;
	temp->data = *data;

	return temp;
}


// MAG 190612 add this overload
// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, char *label, std::string *data) 
{
	xml_element* temp = nullptr;

	if (data == nullptr) return nullptr;

	temp = createElement(parent, label);
	if (temp == nullptr) return nullptr;
	temp->data = *data;

	return temp;
}


// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, CString *label, CString *data)
{
	xml_element* temp = nullptr;
	std::string ss1 = CStringA(*label);
	std::string ss2 = CStringA(*data);

	if (parent == nullptr) return nullptr;
	if (label == nullptr) return nullptr;
	if (data == nullptr) return nullptr;

	temp = createElement(parent, &ss1);
	if (temp == nullptr) return nullptr;
	temp->data = ss2;
	
	return temp;
}


// MAG 190612 add this overload
// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent, char *label, CString *data) 
{
	xml_element* temp = nullptr;
	std::string ss2 = CStringA(*data);

	if (parent == nullptr) return nullptr;
	if (label == nullptr) return nullptr;
	if (data == nullptr) return nullptr;

	temp = createElement(parent, label);
	if (temp == nullptr) return nullptr;
	temp->data = ss2;

	return temp;
}
#endif


// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent,char *label)
{
	xml_element* temp = nullptr;
	xml_element *xp = nullptr;

	if (parent == nullptr) {
		return(nullptr);
	}
	if (label == nullptr) {	// MAG 250916 add check
		return(nullptr);
	}

	try{
		temp = new xml_element;
		if (temp == nullptr){
			//error_string("Error- can not malloc for new token");
			return(nullptr);
		}

		if (parent->subelement == nullptr){
			parent->subelement = temp;
		} else {
			xp = parent->subelement;
			while (xp->next != nullptr){
				xp = xp->next;
			}
			// add it to the list
			xp->next = temp;
		}
		temp->next = nullptr;
		temp->name.assign(label);
		temp->data = "";//.clear();
		temp->indents = parent->indents + 1;
		temp->parent = parent;
		temp->props = nullptr;
		temp->subelement = nullptr;
	}
	catch (const std::exception& e) {
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in createElement!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...){
		lastErrorList.push_back("ERROR: Caught unknown exception in createElement!");
		return nullptr;
	}

	return(temp);
}


// creates a new element, even if name is already used
xml_element 
*mxml::createElement(xml_element *parent,std::string *label)
{
	xml_element* temp = nullptr;
	xml_element* xp = nullptr;

	if (parent == nullptr) {
		return(nullptr);
	}
	if (label == nullptr) {
		return(nullptr);
	}

	try{
		temp = new xml_element;
		if (temp == nullptr){
			//error_string("Error- can not malloc for new token");
			return(nullptr);
		}
		if (parent->subelement == nullptr){
			parent->subelement = temp;
		} else {
			xp = parent->subelement;
			while (xp->next != nullptr){
				xp = xp->next;
			}
			// add it to the list
			xp->next = temp;
		}
		temp->next = nullptr;
		temp->name = *label;
		//strcpy_s(temp->name,label);
		temp->data = "";//.clear();
		temp->indents = parent->indents + 1;
		temp->parent = parent;
		temp->props = nullptr;
		temp->subelement = nullptr;
	}
	catch (const std::exception& e) {
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in createElement!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...){
		lastErrorList.push_back("ERROR: Caught unknown exception in createElement!");
		return nullptr;
	}

	return(temp);
}


// MAG 15SEP09
// creates a new element, even if name is already used, and puts it in order
// based on name of element and value of included property label
xml_element 
*mxml::createElementOrdered(xml_element *parent,char *label, char *propname, char *propval)
{
	xml_element* temp = nullptr;
	xml_element* xp = nullptr;
	xml_element* xpn = nullptr;
	xml_props *testprop = nullptr;

	if (parent == nullptr) return nullptr;
	if (label == nullptr) return nullptr;
	if (propname == nullptr) return nullptr;
	if (propval == nullptr) return nullptr;

	try{
		temp = new xml_element;
		if (temp == nullptr){
			//error_string("Error- can not malloc for new token");
			return(nullptr);
		}
		if (parent->subelement == nullptr){
			parent->subelement = temp;
			temp->next = nullptr;
		} else {
			xp = parent->subelement;
			testprop = mxml::getprop(xp, propname);
			if (testprop->data.compare(propval) > 0){  // is less than first subelement, insert at head of list
				temp->next = xp;
				parent->subelement = temp;
			} else {// work with xp->next, see if new one goes between xp and xp->next
				while ((xp->next != nullptr) && (xp->props != nullptr)){
					testprop = mxml::getprop(xp->next, propname);
					if (testprop == nullptr) break;  // no such prop, add new one here
					if (testprop->data.compare(propval) < 0){
						xp = xp->next;
					} else {
						break;
					}
				}
				// add it to the list
				xpn = xp->next;
				xp->next = temp;
				temp->next = xpn;
			}
		}
		temp->name.assign(label);
		temp->data = "";//.clear();
		temp->indents = parent->indents + 1;
		temp->parent = parent;
		temp->props = nullptr;
		temp->subelement = nullptr;
		addprop(temp, propname, propval);
	}
	catch (const std::exception& e) {
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in createElementOrdered!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...){
		lastErrorList.push_back("ERROR: Caught unknown exception in createElementOrdered!");
		return nullptr;
	}

	return(temp);
}  // end createElementOrdered


// MAG 28JUL08 make a copy of an element, and all subelements and props (recursive)
xml_element 
*mxml::copyElement(xml_element *parent, xml_element *oc)
{
	xml_element* temp = nullptr;
	xml_element* subtemp = nullptr;
	xml_props *tempprop = nullptr;

	if(parent == nullptr) return(nullptr);
	if(oc == nullptr) return(nullptr);

	temp = createElement(parent,&oc->name);
	if(temp == nullptr) return(nullptr);
	
	subtemp = oc->subelement;
	while(subtemp != nullptr){
		copyElement(temp,subtemp);
		subtemp = subtemp->next;
	}
	
	tempprop = oc->props;
	while(tempprop != nullptr){
		addprop(temp,&tempprop->name,&tempprop->data);
		tempprop = tempprop->next;
	}

	return(temp);
}


// MAG 09JUL08 copy of original addprop with char *
xml_props
*mxml::addprop(xml_element* parent, char* name, std::string* data)
{
	std::string tstring = name;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;
	if (data == nullptr) return nullptr;

	return addprop(parent, &tstring, data);
}


/*
xml_props
* mxml::addprop(xml_element* parent, char* name, const char* data)
{
	std::string ldata;
	
	if (name == NULL) return nullptr;
	if (data == NULL) return nullptr;
	ldata = data;

	return addprop(parent, name, &ldata);
}

xml_props
* mxml::addprop(xml_element* parent, const char* name, const char* data)
{
	std::string ldata;
	std::string lname;

	if (name == NULL) return nullptr;
	if (data == NULL) return nullptr;
	lname = name;
	ldata = data;

	return addprop(parent, &lname, &ldata);
}
*/

// MAG 09JUL08 copy of original addprop with char *
xml_props 
*mxml::addprop(xml_element *parent,std::string *name, std::string *data)
{
	struct Txml_props	*temp = nullptr;

	if(parent == nullptr){
		//error_string("Error- nullptr parent in addprop");
		return(nullptr);
	}
	if((name == nullptr)||(name->length() == 0)){
		//error_string("Error in file- no name in addprop");
		return(nullptr);
	}
	if((data == nullptr) || (data->length() == 0)){
		//error_string("Error in file- no data in addprop");
		return(nullptr);
	}

	temp = parent->props;
	while(temp != nullptr){
		if(temp->name.compare(*name) == 0){
			temp->data = *data;
			return(temp);
		}
		temp = temp->next;
	}

	return(createprop(parent,name,data));
}


// MAG 161025
// MAG 240528 modify to use better conversion
xml_props
*mxml::addprop(xml_element *parent, CString name, int data)
{
	std::string sdata;
	std::stringstream os1;

	if (parent == nullptr) return nullptr;

	os1 << data;
	sdata = os1.str();

	CT2CA ws1(name);
	std::string stdname(ws1);

	return(addprop(parent, &stdname, &sdata));
}


// MAG 161025
xml_props 
*mxml::addprop(xml_element *parent, CString name, CString data)
{
	CT2CA pszConvData(data);
	CT2CA pszConvName(name);
	std::string sdata(pszConvData);
	std::string stdname(pszConvName);

	if (parent == nullptr) return nullptr;

	return(addprop(parent, &stdname, &sdata));
}


xml_props 
*mxml::addprop(xml_element *parent,char *name, int data)
{
	std::string junk;
	std::string stdname;
	std::stringstream os1;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;

	os1 << data;
	junk = os1.str();
	stdname = name;

	return(addprop(parent,&stdname,&junk));
}


#ifdef _WIN64
xml_props
*mxml::addprop(xml_element* parent, char* name, size_t data)
{
	std::string junk;
	std::string stdname;
	std::stringstream os1;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;

	os1 << data;
	junk = os1.str();
	stdname = name;

	return(addprop(parent, &stdname, &junk));
}
#endif


xml_props 
*mxml::addprop(xml_element *parent,char *name, unsigned int data)
{
	std::string junk;
	std::string stdname;
	std::stringstream os1;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;

	os1 << data;
	junk = os1.str();
	stdname = name;

	return(addprop(parent,&stdname,&junk));
}


xml_props 
*mxml::addprop(xml_element *parent,char *name, float data)
{
	std::string junk;
	std::string stdname;
	std::stringstream os1;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;

	os1 << data;
	junk = os1.str();
	stdname = name;

	return(addprop(parent,&stdname,&junk));
}


xml_props 
*mxml::addprop(xml_element *parent,char *name, char *data)
{
	std::string junk;
	std::string stdname;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;

	junk = data;
	stdname = name;

	return(addprop(parent,&stdname,&junk));
}


// MAG 161028 add CString version
xml_props 
*mxml::createprop(xml_element *parent, CString name, int data)
{
	char lcs[150] = {};

	if (parent == nullptr) return nullptr;
	if (name.GetLength() == 0) return nullptr;

	strcpy_s(lcs, CStringA(name).GetString());

	return(createprop(parent, lcs, data));
}


// MAG added 09APR07
xml_props 
*mxml::createprop(xml_element *parent,char *name, int data)
{
	std::string junk;
	std::string stdname;
	std::stringstream ss;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;

	stdname = name;
	ss << data;
	junk = ss.str();

	return(createprop(parent,&stdname,&junk));
}


// MAG 09JUL08 copy of original version with char *
xml_props 
*mxml::createprop(xml_element *parent,std::string *name, std::string *data)
{
	struct Txml_props* temp = nullptr;
	struct Txml_props* xp = nullptr;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;
	if (name->length() == 0) return nullptr;
	if (data == nullptr) return nullptr;

	temp = new xml_props;
	if(temp == nullptr){
		//error_string("Error in file- can not malloc in addprop");
		return(nullptr);
	}
	if(parent->props == nullptr){
		parent->props = temp;
	} else {
		xp = parent->props;
		while(xp->next != nullptr){
			xp = xp->next;
		}
		xp->next = temp;
	}
	temp->next = nullptr;
	temp->name=*name;
	temp->data=*data;

	return(temp);
}


// MAG 161028
xml_props 
*mxml::createprop(xml_element *parent, CString name, char *data)
{
	CString cs1;

	if (parent == nullptr) return nullptr;
	if (data == nullptr) return nullptr;

	cs1 = CString(data);

	return(createprop(parent, name, cs1));
}


// MAG161028
xml_props 
*mxml::createprop(xml_element *parent, CString name, CString data)
{
	CT2CA ws1(name);
	CT2CA ws2(data);

	if (parent == nullptr) return nullptr;

	std::string cname(ws1);
	std::string cdata(ws2);

	return(createprop(parent, &cname, &cdata));
}


xml_props 
*mxml::createprop(xml_element *parent,char *name, char *data)
{
	struct Txml_props *temp = nullptr;
	struct Txml_props *xp = nullptr;

	if (parent == nullptr) return nullptr;
	if (name == nullptr) return nullptr;
	if (data == nullptr) return nullptr;

	temp = new xml_props;
	if(temp == nullptr){
		//error_string("Error in file- can not malloc in addprop");
		return(nullptr);
	}
	if(parent->props == nullptr){
		parent->props = temp;
	} else {
		xp = parent->props;
		while(xp->next != nullptr){
			xp = xp->next;
		}
		xp->next = temp;
	}
	temp->next = nullptr;
	temp->name=name;
	temp->data=data;

	return(temp);
}


xml_props 
*mxml::getprop(xml_element *node,char *name)
{
	xml_props *mp = nullptr;

	if((node == nullptr)||(name == nullptr)) return(nullptr);
	if(node->props == nullptr) return(nullptr);
	
	if (strlen(name) == 0) return node->props; // MAG 240528 check for request for first prop

	mp = node->props;
	while(mp != nullptr){
		//if(strcmp(mp->name,name) == 0) return(mp);
		if(mp->name.compare(name) == 0) return(mp);
		mp = mp->next;
	}

	return(nullptr);
}


xml_props
*mxml::getprop(xml_element *node, std::string name)
{
	xml_props *mp = nullptr;

	if (node == nullptr) return nullptr;
	if (node->props == nullptr) return(nullptr);

	if (name.length() == 0) return node->props; // MAG 240528 check for request for first prop

	mp = node->props;
	while (mp != nullptr) {
		//if(strcmp(mp->name,name) == 0) return(mp);
		if (mp->name.compare(name) == 0) return(mp);
		mp = mp->next;
	}

	return(nullptr);
}


xml_props
*mxml::getprop(xml_element *node, CString name)
{
	xml_props *mp = nullptr;
	CT2CA ws1(name);
	std::string ss1(ws1);

	if (node == nullptr) return(nullptr);
	if (node->props == nullptr) return(nullptr);

	if (name.GetLength() == 0) return node->props; // MAG 240528 check for request for first prop

	return(getprop(node, ss1));

}


void 
mxml::print_token(xml_element *pe, FILE *op)
{
	int				i = 0;
	unsigned int	maxcr = 0;
	std::stringstream ss1;
	std::string		ops;
	std::string		ids;
	std::string		props;
	std::string		junk;
	std::string		endstring;
	xml_element		*subs = nullptr;
	struct Txml_props *pr = nullptr;

	if(pe == nullptr) return;
	if(op == nullptr) return;

	if(pe == this->getRoot()){  // we don't really want to print root top level
		subs = pe->subelement;
		while(subs != nullptr){
			print_token(subs,op);
			subs = subs->next;
		}
		return;
	}

	ids = "";
	for(i=0;i<pe->indents;i++) ids += "  ";
	if(pe->name[0] == '!'){  // it's a comment
		if(pe->name[1] == '-'){
			fprintf(op,"<!-- %s -->\n",pe->data.data());
		} else {
			fprintf(op,"<! %s >\n",pe->data.data());
		}
		return;
	}

	pr = pe->props;
	maxcr = 200;  // used for inserting newlines
	if(pr == nullptr){
		props = "";
	} else {
		props = " ";
		while(pr != nullptr){
			ss1.str("");
			ss1 << pr->name.c_str() << "=\"" << pr->data.c_str() << "\"";
			props += ss1.str();
			props += " ";
			pr = pr->next;
		}
	}

	if(pe->subelement != nullptr){  // it has sub elements, no data
		ss1.str("");
		ss1 << ids << "<" << pe->name.c_str() << props << ">";
		ops = ss1.str();
		fprintf(op,"%s\n",ops.data());
		subs = pe->subelement;
		while(subs != nullptr){
			print_token(subs,op);
			subs = subs->next;
		}
		ss1.str("");
		ss1 << ids << "</" << pe->name.c_str() << ">";
		ops = ss1.str();
		fprintf(op,"%s\n",ops.data());
	} else if(pe->data.length() > 0){ 
		ops = ids + "<" + pe->name + props + ">" + pe->data + "</" + pe->name + ">";
		fprintf(op,"%s\n",ops.data());
	} else { // nullptr token
		if(pe->name[0] == '?') 
			endstring = "?";
		else endstring = " /";
		ops = ids + "<" + pe->name + props + endstring + ">";
		fprintf(op,"%s\n",ops.data());
	}

	return;
}  // end print_token


//Output to string version
void 
mxml::print_token(xml_element *pe, char *op)
{
	unsigned int maxcr = 0;
	char *cp = nullptr;
	std::string ops;
	std::string ids;
	std::string props;
	std::string junk;
	std::string endstring;
	std::stringstream ss1;
	xml_element *subs = nullptr;
	struct Txml_props *pr = nullptr;

	if (op == nullptr) return;
	if (pe == nullptr) return;

	cp = op;

	if(pe->name[0] == '!'){  // it's a comment
		if(pe->name[1] == '-'){
			sprintf_s(op,100,"<!-- %s -->",pe->data.data());
		} else {
			sprintf_s(op,100,"<! %s >",pe->data.data());
		}
		return;
	}

	pr = pe->props;
	maxcr = 200;
	if(pr == nullptr){
		props = "";
	} else {
		props = " ";
		while(pr != nullptr){
			ss1 << pr->name << "=\"" << pr->data << "\"";
			props += ss1.str();
			props += " ";
			pr = pr->next;
		}
	}

	if(pe->subelement != nullptr){  // it has sub elements, no data
		ss1.str("");
		ss1 << "<" << pe->name << props << ">";
		ops = ss1.str();

		sprintf_s(cp,150,"%s",ops.data());
		cp += ops.length();//i;

		subs = pe->subelement;
		while(subs != nullptr){
			print_token(subs,cp);
			cp += strlen(cp);
			subs = subs->next;
		}
		sprintf_s(cp,150,"</%s>",pe->name.data());;
		cp += strlen(cp);
	} else if(pe->data.length() > 0){ 
		sprintf_s(cp,150,"<%s%s>%s</%s>",pe->name.data(),props.data(),pe->data.data(),pe->name.data());;
		cp += strlen(cp);
	} else { // nullptr token
		if(pe->name[0] == '?') 
			endstring = "?";
		else endstring = "/";
		// note- %n not supported is VS?  count not used here anyway...
		sprintf_s(cp,150,"<%s%s%s>",pe->name.data(),props.data(),endstring.data());
		cp += strlen(cp);  // MAG 15JUL08 add this line, seems to have been left off
	}  // end else

	return;
}  // end print_token (string version)


// name should NOT start with a /!
// xpath in name is relative to start element
// name should be a branch of start, not start itself
// this subroutine returns a xml_element, a xml_props, or a nullptr
void 
*mxml::add_xpath(xml_element *start, char *name)
{
	xml_element* se = nullptr;
	xml_element *sse = nullptr;// search element
	xml_props *mypr = nullptr;
	char* ch = nullptr;
	char* ch2 = nullptr;
	char junk[50] = {};
	size_t i = 0;

	if(start == nullptr) //return(nullptr);
		start = getRoot();
	if(name == nullptr) return(nullptr);

	if(start->name.compare(name) == 0){ 
		return(start);  //should not happen here
	}
	se = start->subelement;
	sse = start;  // sse is updated to be node xpath will be added to
	
	if(name[0] == '/') ch = &name[1];
	else ch = &name[0];
	while(se != nullptr){
		ch2 = strchr(ch,'/');
		if(ch2 == nullptr){
			i = strlen(ch);
		} else i = ch2-ch;
		strncpy_s(junk,ch,i);
		junk[i] = 0;

		if((junk[0] == '@')&&(ch2 != nullptr)) return(nullptr); // property can't have subelements
		// if it's a property, it will be a prop of start, not of a subelement
		i = 0;
		while(i == 0){
			if(se->name.compare(junk) == 0){  //if(strcmp(se->name,junk) == 0){
				if(ch2 == nullptr) return(se);  // no more xpath to parse- full path requested exists
				i = 1;
				sse = se;
				se = se->subelement;
			} else se = se->next;
			if(se == nullptr) i = 1;
		}
		if(se != nullptr) ch = ch2+1;
	}
	if(ch[0] == '@'){
		mypr = getprop(sse,junk);
		if(mypr != nullptr) return(mypr);
		mypr = addprop(sse,(ch+1),"NO DATA");  // probably be overwritten later
		return(mypr);			
	}			

	while(strlen(ch) > 0){
		ch2 = strchr(ch,'/');
		if(ch2 == nullptr){
			i = strlen(ch);
		} else i = ch2-ch;
		strncpy_s(junk,ch,i);
		junk[i] = 0;
		if(junk[0] == '@'){
			mypr = addprop(sse,ch+1,"NO DATA");
			return(mypr);
		}
		se = addElement(sse,junk);
		if(se == nullptr) return(nullptr);
		sse = se;
		if(ch2 != nullptr){
			ch = ch2+1;
		} else {
			ch += i;
		}
	}

	return(sse);
}  // end add_xpath


// name should NOT start with a /!
// xpath in name is relative to start element
// name should be a branch of start, not start itself
// this subroutine returns a xml_element, a xml_props, or a nullptr
void *mxml::element_by_xpath(xml_element *start, char *name){
	xml_element* se = nullptr;
	xml_element *se2 = nullptr;  //*sse,  search element
	//xml_props *mypr;
	char* ch = nullptr;
	char* ch2 = nullptr;
	char* ch3 = nullptr;
	char junk[50] = {};
	char predicate[100] = {};
	size_t i = 0;

	if(start == nullptr) return(nullptr);
	if(name == nullptr) return(nullptr);

	if(start->name.compare(junk) == 0){
		//myel = start;
		return(start);  //should not happen here
	}

	se = start->subelement;
	
	if(name[0] == '/') ch = &name[1];
	else ch = &name[0];
	
	ch2 = strchr(ch,'/');
	if(ch2 == nullptr){
		i = strlen(ch);
	} else { 
		i = ch2 - ch; 
	}

	strncpy_s(junk,ch,i);
	junk[i] = 0;
	// check to see if there is a predicate [xxx]
	ch3 = strchr(junk,'[');
	if(ch3 != nullptr){ // we may have split it down the middle
		if(strchr(junk,']') == nullptr){  // uh oh
			ch2 = strchr(ch,']');
			i = ch2-ch3;
			strncpy_s(predicate,ch3,i);
			predicate[i] = 0;
			i = ch3-ch;
			junk[i] = 0;  // fix the node name
		}
	}

	if(strcmp(junk,"..") == 0){  // i.e. trying to get to parent
		se2 = (xml_element *)element_by_xpath(se->parent,ch2+1);  // start searching from the parent
		return(se2);  // let them have whatever came back
	}

	if((junk[0] == '@')&&(ch2 != nullptr)) return(nullptr); // property can't have subelements
	// if it's a property, it will be a prop of start, not of a subelement
	if(junk[0] == '@'){
		ch = &junk[1];
		return(getprop(start,ch));
	}

	while(se != nullptr){
		if(se->name.compare(junk) == 0){  //if(strcmp(se->name,junk) == 0){
			if(ch2 == nullptr) return(se);  // no more xpath to parse
			se2 = (xml_element *)element_by_xpath(se,ch2+1);  // recursive
			// this should allow searching through multiple occurences of same
			// type of child node
			if(se2 != nullptr) return(se2);
		}
		se = se->next;
	}

	return(nullptr);
}  // end element_by_xpath


void 
*mxml::set_xpath(xml_element *start, char *name, char *data)
{
	void *mypr = nullptr;

	if (start == nullptr) return(nullptr);
	if (name == nullptr) return(nullptr);
	if (data == nullptr) return(nullptr);

	mypr = element_by_xpath(start,name);
	if(mypr == nullptr){
		mypr = add_xpath(start,name);
		if(mypr == nullptr) return(nullptr);
	}
	// at this point, mypr should NEVER be nullptr, and should always point to
	// the correct node or property
	if(strchr(name,'@') != nullptr){
		((xml_props *)mypr)->data = data;
	} else {
		if(((xml_element *)mypr)->subelement != nullptr) return(nullptr);
		((xml_element *)mypr)->data = data;
	}

	return(mypr);
}


// returns data from named element
// Return value: -1 for error, 0 for not found, 1 for found and dataOut is filled
int 
mxml::getElementData(xml_element *start, char *name, std::string *dataOut)
{
	xml_element* se = nullptr;
	xml_element* sse = nullptr;
	xml_element* se2 = nullptr;  // search element

	if(start == nullptr) return(-1);
	if(name == nullptr) return(-1);
	if (dataOut == nullptr) return(-1);

	if(start->name.compare(name) == 0){
		dataOut->assign(start->name);  // could have just used operator= for these assign statements
		return(1);
	}
	se = start->subelement;

	while(se != nullptr){
		if(se->name.compare(name) == 0){
			dataOut->assign( se->data);
			return(1);
		}
		sse = se->subelement;
		while(sse != nullptr){
			se2 = element_by_name(sse,name);
			if(se2 != nullptr){
				dataOut->assign(se2->data);
				return(1);
			}
			sse = sse->next;
		}
		se = se->next;
	}

	// didn't find it
	dataOut->clear();
	return(0);
}


xml_element
*mxml::GetChildElement(xml_element *start)
{
	if (start == nullptr) return nullptr;
	if (start->subelement == nullptr) return nullptr;

	return start->subelement;
}


// MAG added 161024
// returns pointer to named element, or nullptr (recursive)
// MAG 240528 update to use std::string instead of sketchy length char string
xml_element 
*mxml::element_by_name(xml_element *start, CString name)
{
	CT2CA ws1(name);
	std::string ss1(ws1);

	if (start == nullptr) return nullptr;
	if (name.GetLength() == 0) return nullptr;

	return(element_by_name(start, &ss1));
}


// returns pointer to named element, or nullptr (recursive)
xml_element 
*mxml::element_by_name(xml_element *start, char *name)
{
	xml_element* se = nullptr;
	xml_element* sse = nullptr;
	xml_element* se2 = nullptr;  // search element

	if(start == nullptr) return(nullptr);
	if(name == nullptr) return(nullptr);

	if(start->name.compare(name) == 0) return(start);
	se = start->subelement;

	while(se != nullptr){
		//if(strcmp(se->name,name) == 0) return(se);
		if(se->name.compare(name) == 0) return(se);
		sse = se->subelement;
		while(sse != nullptr){
			se2 = element_by_name(sse,name);
			if(se2 != nullptr) return(se2);
			sse = sse->next;
		}
		se = se->next;
	}

	return(nullptr);
}


// returns pointer to named element, or nullptr (recursive)
xml_element 
*mxml::element_by_name(xml_element *start, std::string *name)
{
	xml_element* se = nullptr;
	xml_element* sse = nullptr;
	xml_element* se2 = nullptr;  // search element

	if (start == nullptr) return(nullptr);
	if (name == nullptr) return(nullptr);

	if (start->name.compare(*name) == 0) return(start);
	se = start->subelement;

	while (se != nullptr){
		if (se->name.compare(*name) == 0) return(se);
		sse = se->subelement;
		while (sse != nullptr){
			se2 = element_by_name(sse, name);
			if (se2 != nullptr) return(se2);
			sse = sse->next;
		}
		se = se->next;
	}

	return(nullptr);
}


// returns pointer to named element with property propreq=propval, or nullptr (recursive)
xml_element 
*mxml::element_by_name(xml_element *start, char *name, char *propreq1, int propval1)
{
	char cpv1[100] = {};

	if (start == nullptr) return(nullptr);
	if (name == nullptr) return(nullptr);
	if (propreq1 == nullptr) return nullptr;

	if (strlen(name) == 0) return nullptr;
	if (strlen(propreq1) == 0) return nullptr;

	sprintf_s(cpv1,100,"%d",propval1);

	return(element_by_name(start,name,propreq1,cpv1));
}


// MAG 161024
xml_element 
*mxml::element_by_name(xml_element *start, CString name, CString propreq1, CString propval1)
{
	char cname[150] = {};
	char cp1[150] = {};
	char cp2[150] = {};

	if (start == nullptr) return(nullptr);

	strcpy_s(cname, CStringA(name).GetString());
	strcpy_s(cp1, CStringA(propreq1).GetString());
	strcpy_s(cp2, CStringA(propval1).GetString());

	return(element_by_name(start, cname, cp1, cp2));
}


// MAG 161025 add this function
// returns pointer to named element with property propreq=propval, or nullptr (recursive)
xml_element 
*mxml::element_by_name(xml_element *start, CString name, CString propreq1, CString propval1, CString propreq2, CString propval2)
{
	char cname[150] = {};
	char cpropreq1[150] = {};
	char cpropreq2[150] = {};
	char cpropval1[150] = {};
	char cpropval2[150] = {};

	if (start == nullptr) return(nullptr);

	strcpy_s(cname, CStringA(name).GetString());
	strcpy_s(cpropreq1, CStringA(propreq1).GetString());
	strcpy_s(cpropval1, CStringA(propval1).GetString());
	strcpy_s(cpropreq2, CStringA(propreq2).GetString());
	strcpy_s(cpropval2, CStringA(propval2).GetString());

	return(element_by_name(start,cname, cpropreq1, cpropval1, cpropreq2, cpropval2));
}


// returns pointer to named element with property propreq=propval, or nullptr (recursive)
xml_element 
*mxml::element_by_name(xml_element *start, char *name, char *propreq1, char *propval1)
{
	xml_element* se = nullptr;
	xml_element* sse = nullptr;
	xml_element* se2 = nullptr;  // search element
	xml_props* pr1 = nullptr;

	if(start == nullptr) return(nullptr);
	if (name == nullptr) return(nullptr);
	if (propreq1 == nullptr) return(nullptr);
	if (propval1 == nullptr) return(nullptr);

	if(start->name.compare(name) == 0){  //if(strcmp(start->name,name) ==0){
		pr1 = getprop(start,propreq1);
		if(pr1 != nullptr)
			//if(strcmp(pr1->data,propval1) == 0) return(start);  // success!
			if(pr1->data.compare(propval1) == 0) return(start);  // success!
	}
	se = start->subelement;

	while(se != nullptr){
		if(se->name.compare(name) == 0){  //if(strcmp(se->name,name) == 0){
			pr1 = getprop(se,propreq1); // MAG changed start to se
			if(pr1 != nullptr)
				//if(strcmp(pr1->data,propval1) == 0) return(se);  // success!
				if(pr1->data.compare(propval1) == 0) return(se);  // success!
		}
		sse = se->subelement;
		while(sse != nullptr){
			se2 = element_by_name(sse,name,propreq1,propval1);
			if(se2 != nullptr) return(se2);
			sse = sse->next;
		}
		se = se->next;
	}

	return(nullptr);
}


// returns pointer to named element with property propreq1=propval1 and propreq2=propval2, or nullptr (recursive)
// NOTE propval1 and propval2 are passed as integers, which are converted to strings for comparison
xml_element 
*mxml::element_by_name(xml_element *start, char *name, char *propreq1, int propval1, char *propreq2, int propval2)
{
	char pv1[20] = {};
	char pv2[20] = {};

	if (start == nullptr) return(nullptr);
	if (name == nullptr) return(nullptr);
	if (propreq1 == nullptr) return(nullptr);
	if (propreq2 == nullptr) return(nullptr);

	sprintf_s(pv1,20,"%d",propval1);
	sprintf_s(pv2,20,"%d",propval2);
	
	return(element_by_name(start, name, propreq1, pv1, propreq2, pv2));
}


// returns pointer to named element with property propreq=propvalpropreq1=propval1 and propreq2=propval2, or nullptr (recursive)
xml_element 
*mxml::element_by_name(xml_element *start, char *name, char *propreq1, char *propval1, char *propreq2, char *propval2)
{
	xml_element *se = nullptr;
	xml_element *sse = nullptr;
	xml_element *se2 = nullptr;  // search element
	xml_props* pr1 = nullptr;
	xml_props* pr2 = nullptr;

	if (start == nullptr) return(nullptr);
	if (name == nullptr) return(nullptr);
	if (propreq1 == nullptr) return(nullptr);
	if (propreq2 == nullptr) return(nullptr);
	if (propval1 == nullptr) return(nullptr);
	if (propval2 == nullptr) return(nullptr);

	if(start->name.compare(name) == 0){ //if(strcmp(start->name,name) ==0){
		pr1 = getprop(start,propreq1);
		pr2 = getprop(start,propreq2);
		if((pr1 != nullptr) &&( pr2 != nullptr))
			//if((strcmp(pr1->data,propval1) == 0)&&(strcmp(pr2->data,propval2) == 0)) return(start);  // success!
			if((pr1->data.compare(propval1) == 0)&&(pr2->data.compare(propval2) == 0)) return(start);  // success!
	}
	se = start->subelement;

	while(se != nullptr){
		if(se->name.compare(name) == 0){//if(strcmp(se->name,name) == 0){
			pr1 = getprop(se,propreq1);
			pr2 = getprop(se,propreq2);
			if((pr1 != nullptr)&&(pr2 != nullptr))
				//if((strcmp(pr1->data,propval1) == 0)&&(strcmp(pr2->data,propval2) == 0)) return(se);  // success!
				if((pr1->data.compare(propval1) == 0)&&(pr2->data.compare(propval2) == 0)) return(se);  // success!
		}
		sse = se->subelement;
		while(sse != nullptr){
			se2 = element_by_name(sse,name,propreq1,propval1,propreq2,propval2);
			if(se2 != nullptr) return(se2);
			sse = sse->next;
		}
		se = se->next;
	}

	return(nullptr);
}


//return:
// 0 for fail
// 1 for success
int 
mxml::read_xml_file(char *ipname)
{
	int i = 0;
	errno_t errt = 0;
#ifdef xxBACEMULATOR
	std::wifstream fsop;

	if (ipname == nullptr)   return(0);
	if (strlen(ipname) == 0) return(0);

	try {
		fsop.open(ipname, std::ios::in);
		if (!fsop.is_open()) return 0;
	}
	catch (const std::exception& e) {
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in read_xml_file!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...) {
		lastErrorList.push_back("ERROR: Caught unknown exception in read_xml_file!");
		return 0;
	}

#else
	FILE *ip = nullptr;

	if (ipname == nullptr) return(0);

	try{  // MAG 08OCT12- on upgrade to VC10, actually got a stack overflow in fopen.  WTF MS?
		//ip = fopen(ipname,"r");
		errt = fopen_s(&ip, ipname, "r"); // MAG 260409 updated to 'safe' version
		if (ip == nullptr) {
			char errMsg[256] = {};
			DWORD attrs = GetFileAttributesA(ipname);
			strerror_s(errMsg, sizeof(errMsg), errt);
			lastErrorList.push_back("read_xml_file error:");
			lastErrorList.push_back(errMsg);
			if (attrs & FILE_ATTRIBUTE_DIRECTORY)	lastErrorList.push_back("NOTE: this is a directory.");
			if (attrs & FILE_ATTRIBUTE_HIDDEN)		lastErrorList.push_back("NOTE: this is a hidden file.");
			if (attrs & FILE_ATTRIBUTE_READONLY)	lastErrorList.push_back("NOTE: this is a read only file.");
			if (attrs & FILE_ATTRIBUTE_SYSTEM)		lastErrorList.push_back("NOTE: this is a system file.");

			return(0);
		}
		i = read_xml_file(ip);
		fclose(ip);
	}
	catch (const std::exception& e) { // MAG 260409 update catch statements
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in read_xml_file!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...) {
		lastErrorList.push_back("ERROR: Caught unknown exception in read_xml_file!");
		return 0;
	}
#endif
	return(i);
}


// MAG 261203 copy from char version
int
mxml::read_xml_file(wchar_t* ipname)
{
	int i = 0;
	errno_t errt = 0;
	FILE* ip = nullptr;

	if (ipname == nullptr) return(0);

	try {  
		errt = _wfopen_s(&ip, ipname, L"r");
		if (ip == nullptr) {
			char errMsg[256] = {};
			strerror_s(errMsg, sizeof(errMsg), errt);
			lastErrorList.push_back("read_xml_file error:");
			lastErrorList.push_back(errMsg);
			return(0);
		}
		i = read_xml_file(ip);
		fclose(ip);
	}
	catch (const std::exception& e) { 
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in read_xml_file!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...) {
		lastErrorList.push_back("ERROR: Caught unknown exception in read_xml_file!");
		return 0;
	}

	return(i);
}



// MAG 260330 add this version
//return:
// 0 for fail
// 1 for success
int
mxml::read_xml_file(CString ipname)
{
	FILE* ip = nullptr;
	int i = 0;
	errno_t	errt = 0;

	if (ipname.GetLength() == 0) return(0);

	try { 
		errt = _wfopen_s(&ip, ipname.GetBuffer(ipname.GetLength()), L"r");
		if (errt != 0) return 0;
		i = read_xml_file(ip);
		if (ip == nullptr) return 0;  //ip should not be null here
		fclose(ip);
	}
	catch (const std::exception& e) {
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in read_xml_file!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...) {
		lastErrorList.push_back("ERROR: Caught unknown exception in read_xml_file!");
		return(0);
	}

	return(i);
}


// MAG 260330 add this version
//return:
// 0 for fail
// 1 for success
int
mxml::read_xml_file(std::string ipname)
{
	FILE* ip = nullptr;
	int i = 0;
	errno_t errt = 0;

	if (ipname.size() == 0) return(0);

	try {
		errt = fopen_s(&ip, ipname.c_str(), "r");
		if (errt != 0) return 0;
		i = read_xml_file(ip);
		fclose(ip);
	}
	catch (const std::exception& e) {
		// Log the error message
		std::stringstream ss1;
		lastErrorList.push_back("ERROR: Caught exception in read_xml_file!");
		ss1 << "ERROR: " << e.what();
		lastErrorList.push_back(ss1.str());
		return 0;
	}
	catch (...) {
		lastErrorList.push_back("ERROR: Caught unknown exception in read_xml_file!");
		return(0);
	}

	return(i);
}


int 
mxml::read_xml_file(FILE *ip)
{
	char* cp1 = nullptr;
	char* cp2 = nullptr;
	xml_element *myel = nullptr;

	if(ip == nullptr) return(0);

	scanline[0] = 0;

	cp2 = next_token(nullptr,ip);
	myel = &xmlRoot;
	while(cp2 != nullptr){
		cp1 = scan_token(myel,cp2,ip);
		cp2 = next_token(cp1,ip);
	}
	
	return(1);
}


char 
*mxml::next_token(char *cp1,FILE *ip)
{
	char *lcp = nullptr;
	char endstring[5] = {};
	int done=0;

	if(cp1 == nullptr)	scanline[0] = 0;
	if(ip == nullptr) return(nullptr);

	strcpy_s(endstring,">");
	while(!done){
		while(cp1 == nullptr){
			if(fgets(readline,2500,ip) == nullptr) return(nullptr);
			strcat_s(scanline, 2500, readline);
			lcp = strstr(scanline,"<");
			if(lcp != nullptr){
				switch(lcp[1]){
					case '!':
						if(strncmp(lcp,"<!--",4)==0) strcpy_s(endstring,"-->");
						else strcpy_s(endstring,">");
						break;
					case '?':
						strcpy_s(endstring,"?>");
						break;
					default:
						strcpy_s(endstring,">");
						break;
				} // end case
			} else strcpy_s(endstring,">");// end if/else
			if(strstr(scanline,endstring/*">"*/))
				cp1 = scanline;
		}

		do{
			lcp = strchr(cp1,'<');  // might be like <!blah blah><xxx>data</xxx>
			if(lcp != nullptr){
				//if((lcp[1] != '!')/*&&(lcp[1] != '?')*/){  // make sure it's not a comment- we don't want those
					return(lcp);
				//}
				lcp++;
			}
			cp1 = lcp;
		} while(lcp != nullptr);
		scanline[0] = 0;
	}

	return(nullptr);
}  // end next_token


// Reads input from icp1 or ip, converts to XML stored in *parent
char 
*mxml::scan_token(xml_element *parent,char *icp1, FILE *ip)
{
	char* cp1 = nullptr;
	char* cp2 = nullptr;
	char* cp3 = nullptr;
	char junk[2000] = {};
	char junk2[2000] = {};
	xml_element *myel = nullptr;
	size_t i = 0;
	size_t j = 0;
	int isempty = 0;

	if (parent == nullptr) return(nullptr);
	if (icp1 == nullptr) return(nullptr);
	if (ip == nullptr) return(nullptr);

	cp1 = icp1;
	i = strlen(cp1);
	if (i == 0) return nullptr;

	//if(strstr(cp1,"propDefn/") != nullptr)  // used for debugging only!!!
	//	j = 1;
	
	j = 0;
	while((isspace(cp1[0]))&&(j++ < i)) cp1++;
	if((j == i)||(cp1[0] != '<'))
		return(nullptr);
	cp1++;
	if (strncmp(cp1, "< ", 2) == 0)
		return nullptr;  // MAG 190607 found malformed XML
	// search for commented out segments
	if(cp1[0] == '!'){
		if(strncmp(cp1,"!--",3)==0){
			cp2 = strstr(cp1,"-->");
			if(cp2 == nullptr) return(nullptr);
			myel = createElement(parent,"!--");
			myel->data.assign(&cp1[4],cp2-&cp1[4]);
			// is this line below necessary now? Update it is not.
			//myel->data[cp2-&cp1[4]]=0;

			return(cp2+3);
		}
		if(cp1[0] == '!'){  // i.e. of the format <! blah>
			cp2 = strstr(cp1,">");			if(cp2 == nullptr) return(nullptr);
			myel = createElement(parent,"!");
			myel->data.assign(&cp1[1],cp2-&cp1[1]);
			myel->data[cp2-&cp1[1]] = 0;

			return(cp2+1);
		}
	}

	cp2 = strchr(cp1,' ');
	if(cp2 == nullptr){
		cp2 = strchr(cp1,'>');
		if(cp2 == nullptr) 
			return(nullptr);
	} 
	cp3 = strchr(cp1,'>');
	if((cp3!=nullptr)&&(cp3 < cp2)) cp2 = cp3;  // i.e. <xxx>y y y</xxx>
	// check for <xxx/>
	if(cp2[-1] == '/') isempty = 1;

	strncpy_s(junk,cp1,(cp2-cp1));
	junk[cp2-(cp1+isempty)] = 0;
	if (strlen(junk) == 0) return nullptr; // MAG 190607 Malformed XML
	myel = createElement(parent,junk);
	if(cp2[0] == '>') cp1 = cp2;
	else cp1 = cp2+1;

	// scan for properties or empty tag /> marker
	while(cp1[0] != '>'){
		while(isspace(cp1[0])) cp1++;
		if((strncmp(cp1,"/>",2) == 0)||(strncmp(cp1,"?>",2) == 0)){
			cp1+=2;
			//sprintf_s(gljunk,"%*sFind element named '%s'",3*myel->indents," ",myel->name.data());
			//error_string(gljunk);
			return(cp1);  // it's an empty tag
		}
		cp2 = strchr(cp1,'=');
		if (cp2 == nullptr) {
			cp3 = fgets(scanline, 4799, ip);
			if (cp3 == nullptr) {	// MAG 200113 add this check
				return nullptr; // end of file
			}
			cp1 = scanline;
			continue;
			//break;
		}
		strncpy_s(junk,cp1,cp2-cp1);
		junk[cp2-cp1] = 0;
		cp1 = cp2+1;
		if (*cp1 == ' ') cp1++;  // MAG 260424 advance one space if formatted like 'xxx = "yyy" ' (extra spaces around =)
		if((cp1[0] == '\'')||(cp1[0] == '\"')){
			cp1++;
			cp2 = cp1;
			i = strlen(cp1);
			j = 0;
			while((cp2[0] != '\'')&&(cp2[0] != '\"')&&(j < i)){
				j++;
				cp2++;
			}
			if(j == i) return(nullptr);  // property not properly formed
			i = cp2-cp1;
			//i--;  // take off the ' or "
			strncpy_s(junk2,cp1,i);
			junk2[i] = 0;
			cp1 = cp2+1;
		} else { // single word, not surrounded by ' or "
			cp2 = strchr(cp1,' ');
			if(cp2 == nullptr) return(nullptr);
			i = cp2-cp1;
			strncpy_s(junk2,cp1,i);
			junk2[i] = 0;
			cp1 = cp2;
		}
		createprop(myel,junk,junk2);
		while (isspace(cp1[0])) cp1++;
	}
	if(cp1[-1] == '/'){  // empty element has slipped through
		cp1++;
		return(cp1);
	}
	i = 3*myel->indents;
	if(i > 24) i = 24;
	//sprintf_s(gljunk,"%*sFind element named '%s'",i," ",myel->name.data());
	//error_string(gljunk);
	
	// there should now be either data or sub-elements, then an ending tag
	cp1++;  // move it past the '>'
	// bump up to end of whitespace
	do{
		cp2 = GetNextString(cp1,junk);
		if(cp2 == nullptr){
			if (fgets(scanline, 4799, ip) == nullptr) {
				return nullptr;
			}
			cp1 = scanline;
		} else cp1 = cp2;  // MAG 13JUL05 add else statement
	} while(cp2 == nullptr);

	//  MAG 200117 search for case <data></data> (yes MS Excel prints out cells like this)

	if ((cp2[-1] == '>') && (cp2[0] == '<')&&(cp2[1] == '/')) {	// found malformed XML- empty cell. Need to advance cp2 and return
		cp2 = strchr(cp1, '>');
		if (cp2 != nullptr) cp2++; // this should always happen
		return cp2;
	}

	// junk now contains next string, whatever it is.
	// at this point, it should NOT be the end tag
	if(junk[0] == '<'){  // sub-elements!  Go recursive.
		do{
			cp2 = scan_token(myel,cp1,ip);
			cp1 = cp2;
			cp2 = GetNextString(cp1,junk);
			if(cp2 == nullptr){
				if (fgets(scanline, 4799, ip) == nullptr) {
					return nullptr;
				}
				cp1 = scanline;
				cp2 = GetNextString(cp1,junk);
			} else cp1 = cp2;
		} while(strncmp(junk,"</",2) != 0);
		// cp2 should be pointing at </xxx>
		cp2 += myel->name.length() + 3;// strlen(myel->name) +3;  // 3 is </ and >
		//cp2 = strchr(
	} else { // there's data!
		// it is all on one line like <xxx>yyy</xxx>, or it is not.
		cp2 = strchr(cp1,'<');
		if(cp2 != nullptr){		// it's on one line, yay.
			strncpy_s(junk2,cp1,(cp2-cp1));
			junk2[cp2-cp1] = 0;
			//strcpy_s(myel->data,junk2);
			myel->data = junk2;
			// move the pointer past end
			cp1 = cp2+2;  // there's a < and a / (hopefully)
			i = myel->name.length();//strlen(myel->name);
			if(myel->name.compare(0,i,cp1) != 0){//if(strncmp(myel->name,cp1,i) != 0){
				// not much to do about it actually...
				//error_string("Error in file- data element improperly terminated.");
			}
			cp2 = strchr(cp1,'>')+1;  // put it past the end tag
		} else {				// it's not.
			i = strlen(cp1);
			if(cp1[i-1] == '\n') cp1[i-1] = 0;
			//strcpy_s(myel->data,cp1);  // take the whole thing
			myel->data = cp1;  // take the whole thing
			cp2 = nullptr;
			// get the next line, strip off the </xxx>
			cp1 = nullptr;
			do{
				if(fgets(scanline,4799,ip) == nullptr) return(nullptr);
				cp1 = strchr(scanline,'<');
				if(cp1 == nullptr){  // more data?
					cp1 = scanline;
					i = 0;
					while((isspace(cp1[0]))&&(i < (int)strlen(scanline))){
						i++;
						cp1++;
					}
					if(i < (int)strlen(scanline)){
						if(scanline[strlen(scanline)-1] == '\n'){
							scanline[strlen(scanline)-1] = 0;
						}
						//strcat_s(myel->data,cp1);
						myel->data += cp1;
					}
					cp1 = nullptr;
				}
			} while(cp1 == nullptr);
			cp1+=2;  // move it past the </

			i = myel->name.length();//strlen(myel->name);
			if(myel->name.compare(0,i,cp1) != 0){//if(strncmp(myel->name,cp1,i) != 0){
				// not much to do about it actually...
				//error_string("Error in file- data element improperly terminated.");
			}
			cp2 = strchr(cp1,'>')+1;  // put it past the end tag
		}
		//sprintf_s(gljunk,"%*s -containing data '%s'",3*myel->indents," ",myel->data.data());
		//error_string(gljunk);
	}
	//sprintf_s(gljunk,"%*sEnd element named '%s'",3*myel->indents," ",myel->name.data());
	//error_string(gljunk);
	if( *cp2 == '>') cp2++;

	return(cp2);
}  // end scan_token


// extracts next name from source, copies it to dest, returns location after dest or nullptr on failure
// 1 bump up past whitespace
// 2 if we're out of string, return nullptr
// 3 check that string contains entire token- if not, return nullptr
char 
*mxml::GetNextString(char *source,char *dest)
{
	char *pj = nullptr;
	size_t i = 0;
	size_t j = 0;
	
	if (source == nullptr) return(nullptr);
	if (dest == nullptr) return(nullptr);

	pj = source;
	i = strlen(source);
	for(size_t i2=0;i2<i;i2++){
		if(source[i2] == '\n') source[i2] = ' ';
		if(source[i2] == '\t') source[i2] = ' ';
		if(source[i2] == '\'') source[i2] = '\"';  // we only use double-quotes in XML
	}

	// This catches non standard characters
	while ((j < i) && (pj[0] < 0)) {
		j++;
		pj++;
	}

	// bump up to whitespace
	while((j < i)&&(isspace(pj[0]))){
		j++;
		pj++;
	}
	// if we've reached the end, return nullptr
	if(j == i) return(nullptr);
	
	// MAG 13JUL05 try this simplification
	i = strlen(pj);
	if (i > 2000) 
		i = 2000;
	strncpy_s(dest,2000,pj,i);

	return(pj);
}  // end GetNextString


// returns 1 if node has property, 0 if it doesn't
int 
mxml::hasProp(xml_element *node, char *prop)
{
	xml_props *mp = nullptr;

	if (node == nullptr) return(0);
	if (prop == nullptr) return(0);

	if(node->props == nullptr) return(0);
	mp = node->props;
	while(mp != nullptr){
		if(mp->name.compare(prop) == 0) return(1);//if(strcmp(mp->name,prop) == 0) return(1);
		mp = mp->next;
	}

	return(0);
}


void 
mxml::addStylesheet(char* href, char* type)
{
	xml_element* newxsl = nullptr;
	xml_element* px = nullptr;
	char ltype[100] = "text/xsl";

	if (href == nullptr) return;
	if (type == nullptr) return;
	
	if (strlen(type) > 1){
		strncpy_s(ltype, type, 95);
	}

	px = element_by_name(&xmlRoot,"?xml-stylesheet");
	if(px != nullptr){
		addprop(px,"href",href);
		addprop(px,"type",type);
		return;
	}
	newxsl = new xml_element;
	if(newxsl == nullptr) return;
	px = element_by_name(&xmlRoot,"?xml");
	if(px == nullptr) return;
	newxsl->next = px->next;
	px->next = newxsl;
	newxsl->indents = 0;
	newxsl->parent = &xmlRoot;
	newxsl->subelement = nullptr;
	//strcpy_s(newxsl->name,"?xml-stylesheet");
	newxsl->name = "?xml-stylesheet";
	newxsl->data = "";//.clear();
	newxsl->props = nullptr;
	addprop(newxsl,"href",href);
	addprop(newxsl,"type",type);

	return;
}


void 
mxml::printCSV(xml_element *start,CString label, FILE *op)
{
	xml_element *temp = nullptr;
	xml_props *temppr = nullptr;
	CString label2;
	char label2works[400] = {};  // MAG added 07OCT12 because label2.format failed with VS10 upgrade
	CStringA labela = CStringA(label.GetString());
	CString cslabel;

	if (start == nullptr) return;
	if (op == nullptr) return;
	if (label.GetLength() == 0) return;

	// If this line doesn't work as intended compiler suggests %hS and %TS
	sprintf_s(label2works,"%ls,%hS",label.GetString(),start->name.c_str());  // check if first format is correct
	fprintf(op,"%s\n",label2works);
	temppr = start->props;
	while(temppr != nullptr){
		fprintf(op,"%s,@%s\n",label2works,temppr->name.data());
		temppr = temppr->next;
	}
	if(start->subelement != nullptr){
		temp = start->subelement;
		while(temp != nullptr){
			cslabel = CString(label2works);
			printCSV(temp,cslabel,op);
			//printCSV(temp, label2works, op);
			temp = temp->next;
		}
	}

	label.ReleaseBuffer();

	return;
}


// MAG this is reduncant after addition of error list
void 
mxml::getLastError(char *errortext)
{
	if(errortext == nullptr) return;

	strcpy_s(errortext,100,lastError);
	lastError[0] = 0;

	return;
}


// if next prop is not null, returns error
int 
mxml::deleteProperty(xml_props *doa)
{
	if(doa == nullptr) return(0);
	if(doa->next != nullptr) return(0);

	doa->data.~basic_string();
	doa->name.~basic_string();
	delete doa;
	doa = nullptr;

	return(1);
}


int 
mxml::deletePropertyAfter(xml_props *doa)
{
	xml_props *temp = nullptr;

	if(doa == nullptr) return(0);
	if(doa->next == nullptr) return(0);

	temp = doa->next;
	doa->next = temp->next;
	temp->next = nullptr;
	
	return(deleteProperty(temp));
}


void 
mxml::deleteElement(xml_element *doa)
{
	xml_element *xel = nullptr;

	if(doa == nullptr) return;

	while(doa->subelement != nullptr){
		xel = doa->subelement;
		while(xel->next != nullptr) xel = xel->next;
		deleteElement(xel);
	}
	while((doa->props != nullptr)&&(doa->props->next != nullptr)){
		deletePropertyAfter(doa->props);
	}
	deleteProperty(doa->props);
	if(doa->parent != nullptr) {
		xel = doa->parent->subelement;  // parent is null for root element
		if(xel == doa){  // i.e. it's the first child element
			doa->parent->subelement = doa->next;
		} else { // find it in the list
			while((xel->next != nullptr)&&(xel->next != doa)) xel = xel->next;  // and let's hope it's in the list
			if(xel != nullptr) xel->next = doa->next;  // unlink doa
		}
		delete doa;
	}
	doa = nullptr;

	return;
}

// MAG 261203 add function
// Purpose: Allows extraction of error messages from the lastErrorList string vector
// op must be allocated to at least 200 chars!
// Returns: Count of remaining lines in lastErrorList, or -1 for error.
int 
mxml::GetLastError(char* op)
{
	if (op == NULL) return -1;
	if (lastErrorList.size() == 0) return -1;  // not zero here to differentiate between first read with no strings and series of reads ending in zero strings

	try {
		_snprintf_s(op, 200, 200, "%s", lastErrorList[0].c_str());
		lastErrorList.erase(lastErrorList.begin());
	}
	catch (const std::exception& e) { // can't really log this error...
		return -1;
	}
	catch (...) {
		return -1;
	}

	return lastErrorList.size();
}