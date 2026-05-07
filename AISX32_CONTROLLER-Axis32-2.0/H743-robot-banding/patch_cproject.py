import xml.etree.ElementTree as ET

cproject_path = r"Q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\.cproject"
tree = ET.parse(cproject_path)
root = tree.getroot()

includes_to_add = [
    "../Core/Src/Ether/soem_core_lib/include",
    "../Core/Src/Ether/port_stm32"
]

modified = False
for option in root.findall(".//option[@name='Include paths (-I)']"):
    existing = [listOptionValue.attrib.get('value') for listOptionValue in option.findall("listOptionValue")]
    for inc in includes_to_add:
        if inc not in existing:
            new_opt = ET.Element("listOptionValue")
            new_opt.set("builtIn", "false")
            new_opt.set("value", inc)
            option.append(new_opt)
            modified = True

if modified:
    tree.write(cproject_path, encoding="UTF-8", xml_declaration=True)
    print("Patched .cproject with new include paths.")
else:
    print("Include paths already present.")
