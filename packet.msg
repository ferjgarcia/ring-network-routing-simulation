packet Packet {
    int source;
    int destination;
    int hopCount = 0;
    //agrego esto, para el algoritmo
    bool IsHello = false;
    bool IsEcho = false;
    int HelloOrigen;    // para saber quien mando el hello
}
