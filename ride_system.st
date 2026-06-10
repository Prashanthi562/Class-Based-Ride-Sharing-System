"A ride sharing system was designed to be implemented, based on concepts of object-oriented programming including inheritance and polymorphism. 
For modeling the real-life ride management and fare calculations behavior, different ride types, drivers, and riders were modeled."

"Defining base class for ride structure"
Object subclass: Ride [
    | rideID pickupLocation dropoffLocation distance |

    "Creating new ride with initialization values"
    Ride class >> new: id pickup: p dropoff: d distance: dist [
        ^ self new initialize: id pickup: p dropoff: d distance: dist
    ]

    "Initializing ride details"
    initialize: id pickup: p dropoff: d distance: dist [
        rideID := id.
        pickupLocation := p.
        dropoffLocation := d.
        distance := dist.
        ^ self
    ]

    "Calculating default fare based on distance"
    fare [
        ^ distance * 10
    ]

    "Displaying ride information"
    rideDetails [
        Transcript show: 'Ride ID: ', rideID printString; cr.
        Transcript show: 'Pickup: ', pickupLocation; cr.
        Transcript show: 'Dropoff: ', dropoffLocation; cr.
        Transcript show: 'Distance: ', distance printString; cr.
        Transcript show: 'Fare: ', (self fare) printString; cr.
    ]
]


"Defining standard ride type with modified fare"
Ride subclass: StandardRide [
    fare [
        ^ distance * 8
    ]
]


"Defining premium ride type with higher fare calculation"
Ride subclass: PremiumRide [
    fare [
        ^ distance * 15
    ]
]


"Creating driver class to store driver details and rides"
Object subclass: Driver [
    | driverID name rating assignedRides |

    "Initializing driver information"
    Driver class >> new: id name: n rating: r [
        ^ self new initialize: id name: n rating: r
    ]

    initialize: id name: n rating: r [
        driverID := id.
        name := n.
        rating := r.
        assignedRides := OrderedCollection new.
        ^ self
    ]

    "Adding ride to driver record"
    addRide: ride [
        assignedRides add: ride.
    ]

    "Displaying driver information"
    getDriverInfo [
        Transcript show: 'Driver ID: ', driverID printString; cr.
        Transcript show: 'Name: ', name; cr.
        Transcript show: 'Rating: ', rating printString; cr.
        Transcript show: 'Total Rides: ', assignedRides size printString; cr.
    ]
]


"Creating rider class to manage ride requests"
Object subclass: Rider [
    | riderID name requestedRides |

    "Initializing rider details"
    Rider class >> new: id name: n [
        ^ self new initialize: id name: n
    ]

    initialize: id name: n [
        riderID := id.
        name := n.
        requestedRides := OrderedCollection new.
        ^ self
    ]

    "Storing requested rides"
    requestRide: ride [
        requestedRides add: ride.
    ]

    "Displaying rider ride history"
    viewRides [
        Transcript show: 'Rider ID: ', riderID printString; cr.
        Transcript show: 'Name: ', name; cr.
        Transcript show: 'Ride History:'; cr.

        requestedRides do: [:r |
            r rideDetails.
        ].
    ]
]


"Creating ride objects"
| r1 r2 r3 list driver rider |

r1 := StandardRide new: 101 pickup: 'A' dropoff: 'B' distance: 10.
r2 := PremiumRide new: 102 pickup: 'C' dropoff: 'D' distance: 8.
r3 := StandardRide new: 103 pickup: 'E' dropoff: 'F' distance: 15.

"Storing rides in collection"
list := OrderedCollection new.
list add: r1; add: r2; add: r3.

"Displaying polymorphism behavior"
Transcript show: 'POLYMORPHISM DEMO '; cr.

list do: [:r |
    r rideDetails.
].

"Creating driver and assigning rides"
driver := Driver new: 1 name: 'John' rating: 4.
driver addRide: r1.
driver addRide: r2.
driver getDriverInfo.

"Creating rider and requesting rides"
rider := Rider new: 201 name: 'Alice'.
rider requestRide: r1.
rider requestRide: r3.
rider viewRides.