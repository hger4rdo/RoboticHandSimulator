#include "hand/Hand.hpp"
#include <stdexcept>
#include <cstddef>
// CONSTRUCTOR

Hand::Hand(
    const SpatialFinger<2>& thumb,
    const SpatialFinger<3>& index,
    const SpatialFinger<3>& middle,
    const SpatialFinger<3>& ring,
    const SpatialFinger<3>& pinky
):
    thumb(thumb),
    fingers{
        {"index", index},
        {"middle", middle},
        {"ring", ring},
        {"pinky", pinky}
    }
{}


// SETTERS

void Hand::SetAngle(
    const std::string& name,
    int i,
    double angle
){
    //Hacemos una excepcion con el dedo pulgar
    if(name == "thumb"){
        thumb.SetAngle(i, angle);
    }
    //Tomamos alguno de los dedos de tres falanges
    else{
        fingers.at(name).SetAngle(i, angle);
    }

}


void Hand::SetAngles(
    const std::string& name,
    const std::vector<double>& angles
){
    //Hacemos una excepcion con el dedo pulgar
    //Actualizamos todos sus angulos con base en un vector
    if(name == "thumb"){
        //Advertencia
        if(angles.size() != 2)
            throw std::invalid_argument(
                "El pulgar requiere dos angulos"
            );

        for(std::size_t i = 0; i < angles.size() ; i++)
            thumb.SetAngle(i, angles[i]);
    }
    //Tomamos alguno de los dedos de tres falanges
    else{
        //Obtenemos el dedo que queremos modificar
        auto& finger = fingers.at(name);
        //Advertencia
        if(angles.size() != 3)
            throw std::invalid_argument(
                "El dedo requiere tres angulos"
            );

        for(std::size_t i = 0; i < angles.size() ; i++)
            finger.SetAngle(i, angles[i]);
    }

}


void Hand::SetOrientation(
    const std::string& name,
    double theta
){
    //Hacemos una excepcion con el dedo pulgar
    if(name == "thumb"){
        thumb.SetOrientation(theta);
    }
    //Tomamos alguno de los dedos de tres falanges
    else{
        fingers.at(name).SetOrientation(theta);
    }

}


// GETTERS

const SpatialFinger<2>& Hand::GetThumb() const{
    return thumb;
}


const SpatialFinger<3>& Hand::GetFinger(
    const std::string& name
) const{
    return fingers.at(name);
}


const std::unordered_map<std::string, SpatialFinger<3>>&
Hand::GetFingers() const{
    return fingers;
}

//Metodos adicionales

// Regresamos a la posicion relajada de la mano
void Hand::Reset(){

    // Restauramos el pulgar
    for(int i = 0; i < 2; i++){
        thumb.SetAngle(i, 0.0);
    }

    thumb.SetOrientation(thumb.GetInitAngle());

    // Restauramos los dedos de tres falanges
    for(auto& [name, finger] : fingers){

        for(int i = 0; i < 3; i++){
            finger.SetAngle(i, 0.0);
        }

        finger.SetOrientation(finger.GetInitAngle());
    }
}