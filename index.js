const addon = require('./build/Release/addon.node');

console.time("native");
console.log(addon.sumUpTo(1e8));
console.timeEnd("native");
