#include "warehouse_topology.h"
#include <iostream>
#include <qdebug.h>
#include <qlogging.h>
#include"format_mwms/validate_schema.h"

#include<thread>
#include"format_mwms/IO_file_format/file_reader.h"
warehouse_topology::warehouse_topology()
{

}


void warehouse_topology::serialize()
{

    ts.set<"zone">(this->zone);
    ts.set<"rows">(this->rows);
    ts.set<"rack">(this->rack);
    ts.set<"section">(this->sections);
    ts.set<"stage">(this->stage);
    ts.set<"cell">(this->cells);

    this->formaterd(&ts);

    //file_formater f;
    // f.formater(ts,"topology");


}

void warehouse_topology::formaterd(std::any serializble_obkect)
{

    std::thread t([this](){
        writter.write_async(ts);
        m_sender s;

        //writed_finished.emit_signal();
    });

    t.join();

    return;
}
