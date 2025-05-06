/******************************************************************************/
float tracking_offset (void)
{
    float offset = 0;
    if (wall.left) {
        // current > reference needs CW rotate i.e. offset must be negative
        // so subtract current from reference
        if ((sensor_current[L60] > sensor_reference[L60]+DEADBAND) || 
                (sensor_current[L60] < sensor_reference[L60]-DEADBAND))
        {
            offset = (float)(sensor_reference[L60] - sensor_current[L60]);    
        }  
    } else {
        if (wall.right) {
        // current > reference needs ACW rotate i.e. offset must be positive
        // so subtract reference from current
            if ((sensor_current[R60] > sensor_reference[R60]+DEADBAND) || 
                    (sensor_current[R60] < sensor_reference[R60]-DEADBAND))
            {
                offset = (float)(sensor_current[R60] - sensor_reference[R60]);    
            } 
        }
    }
    offset = offset * KPTRACK;                  // apply controller gain   
    if (offset < -MAX_ROT) offset = -MAX_ROT;       // limit controller range
    if (offset > MAX_ROT) offset = MAX_ROT;         // limit controller range
    return offset;    
}
   
